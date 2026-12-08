/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// How it works (SDL3_mixer 3.2.6, its header SDL_mixer.h):
// - a Sound is a MIX_Audio. SDL3_mixer counts its references: a track that
//   plays it keeps it, so a sound the program drops while it plays goes on;
// - a Voice is one of the tracks (MIX_Track) of a pool: play() takes a track
//   that no Voice object holds and that is silent, else makes one (at most
//   MAX_VOICES). A Voice object the program drops lets its track play to its
//   end, then the track is taken again;
// - a sound streamed (stream: true) is read from its bytes while it plays:
//   SDL3_mixer gets its own copy (SDL_malloc, freed by SDL3_mixer with the
//   MIX_Audio: MIX_LoadAudioNoCopy, free_when_done), so the bytes of the
//   program may go; a sound decoded at once reads them during newSound only;
// - the mix (user, 2026-12-07: crackling when sounds mixed): the mixer works
//   at AUDIO_HEADROOM of the volume, and its post-mix callback brings it back
//   up through a limiter (audio_limiter.h) before the device;
// - the clock (time()) counts the frames mixed, in the post-mix callback. A
//   play at a time to come (play({ at })) sets its track up at once but
//   leaves it pending: the post-mix callback starts it when the next block
//   would get it closest to its time, so it is heard within half a block
//   (SDL3_mixer starts a track only at a block: about 10 ms). That callback
//   runs on the audio thread with the mixer locked (SDL3_mixer's lock is its
//   output stream's, recursive), so it may start tracks, and the program's
//   thread takes the same lock (MIX_LockMixer) to touch the slots.

#include "audio_module.h"
#include "audio_limiter.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include <atomic>

#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>

#include "jsbind.h"
#include "modules.h"

namespace {

// The voices that can play at once.
constexpr int MAX_VOICES = 64;

// The pitch ratios SDL3_mixer takes (MIX_SetTrackFrequencyRatio).
constexpr float PITCH_MIN = 0.01f;
constexpr float PITCH_MAX = 100.0f;

// A track of the pool. Its fields and the slot count are touched with the
// mixer locked: the audio thread reads them (the pending plays).
struct VoiceSlot {
    MIX_Track         *track;          // owned (MIX_DestroyTrack at the end of the run)
    uint32_t           generation;     // counts the plays of the track: a Voice knows its own
    bool               held;           // a Voice object of the program holds it
    bool               pending;        // set up, started by the audio thread at startFrame
    int64_t            startFrame;     // the clock's frame it starts at, when pending
    bool               loop;           // played for ever (when it starts)
};

// The audio of qjsfx-run.
struct Audio {
    MIX_Mixer         *mixer;          // nullptr: no audio device
    VoiceSlot          slots[MAX_VOICES];  // the tracks made in this run
    int                slotCount;      // how many
    Limiter            limiter;        // the audio thread's (the post-mix callback)
    std::atomic<int64_t> mixedFrames;  // the clock: frames mixed since the device opened
    std::atomic<int>   clockRate;      // its frames per second (the mix's rate); 0: none yet
};

Audio audio = {};

/**
 * The stereo gains of a pan from -1 (left) to 1 (right): the far side
 * fades, the near one stays at 1.
 */
MIX_StereoGains stereoOf(float pan) {
    MIX_StereoGains gains;
    gains.left = pan > 0 ? 1.0f - pan : 1.0f;
    gains.right = pan < 0 ? 1.0f + pan : 1.0f;
    return gains;
}

/**
 * A slot for a new play: one no Voice holds, neither pending nor playing,
 * else a new one. -1 when MAX_VOICES play. With the mixer locked.
 */
int freeSlot() {
    // a track free again
    for (int i = 0; i < audio.slotCount; i++) {
        VoiceSlot *slot = &audio.slots[i];
        bool isFree = !slot->held && !slot->pending && !MIX_TrackPlaying(slot->track);
        if (isFree) {
            return i;
        }
    }

    // else a new track
    if (audio.slotCount == MAX_VOICES) {
        return -1;
    }

    MIX_Track *track = MIX_CreateTrack(audio.mixer);
    if (track == nullptr) {
        return -1;
    }

    VoiceSlot *slot = &audio.slots[audio.slotCount];
    slot->track = track;
    slot->generation = 0;
    slot->held = false;
    slot->pending = false;
    audio.slotCount++;
    return audio.slotCount - 1;
}

/**
 * Starts the track of 'slot', set up already (loops -1: for ever).
 */
void startSlot(VoiceSlot *slot) {
    SDL_PropertiesID playOptions = SDL_CreateProperties();
    SDL_SetNumberProperty(playOptions, MIX_PROP_PLAY_LOOPS_NUMBER, slot->loop ? -1 : 0);
    MIX_PlayTrack(slot->track, playOptions);
    SDL_DestroyProperties(playOptions);
}

/**
 * The clock's frame of a time in seconds (time()'s); 0 before the mix
 * started.
 */
int64_t frameOfTime(double seconds) {
    int rate = audio.clockRate.load();
    return (int64_t)llround(seconds * rate);
}

} // namespace

// The JS classes, in their own namespace (as the graphics module).
namespace api {

// The options of newSound.
struct SoundOptions {
    bool               stream = false;  // decoded while it plays (music), else at once
};
JS_STRUCT(SoundOptions, stream);

// The options of play.
struct PlayOptions {
    double             volume = 1.0;    // 0 silent, 1 as recorded, more amplifies
    double             pan = 0.0;       // -1 left .. 1 right
    double             pitch = 1.0;     // speed ratio: 2 an octave up
    bool               loop = false;    // for ever, until stop()
    double             at = -1;         // seconds of time() it starts at; past: at once
};
JS_STRUCT(PlayOptions, volume, pan, pitch, loop, at);

// A play of a sound (JS class Voice).
class Voice {
    JS_CLASS(Voice);

public:
    int                slot = -1;       // its track among audio.slots
    uint32_t           generation = 0;  // the play of that track it is

    /**
     * The slot of this play, or nullptr when it is no longer this play's.
     */
    VoiceSlot *ownSlot() const {
        bool owns = slot >= 0 && slot < audio.slotCount && audio.slots[slot].generation == generation;
        return owns ? &audio.slots[slot] : nullptr;
    }

    /**
     * The track of this play, or nullptr when it is no longer this play's.
     */
    MIX_Track *track() const {
        VoiceSlot *played = ownSlot();
        return played != nullptr ? played->track : nullptr;
    }

    /**
     * voice.stop(): silent at once (a play to come: never started).
     */
    JS_EXPORT(stop) void stop() {
        MIX_LockMixer(audio.mixer);
        VoiceSlot *played = ownSlot();
        if (played != nullptr) {
            played->pending = false;
            MIX_StopTrack(played->track, 0);
        }

        MIX_UnlockMixer(audio.mixer);
    }

    /**
     * voice.isPlaying(): true until it ends or is stopped (a play to come
     * included).
     */
    JS_EXPORT(isPlaying) bool isPlaying() {
        MIX_LockMixer(audio.mixer);
        VoiceSlot *played = ownSlot();
        bool playing = played != nullptr && (played->pending || MIX_TrackPlaying(played->track));
        MIX_UnlockMixer(audio.mixer);
        return playing;
    }

    /**
     * voice.setVolume(v): 0 silent, 1 as recorded.
     */
    JS_EXPORT(setVolume) void setVolume(double volume) {
        if (volume < 0) {
            return (void)js::fail<js::RangeError>("setVolume: the volume must be 0 or more");
        }

        MIX_Track *played = track();
        if (played != nullptr) {
            MIX_SetTrackGain(played, (float)volume);
        }
    }

    /**
     * voice.setPan(p): -1 left .. 1 right.
     */
    JS_EXPORT(setPan) void setPan(double pan) {
        if (pan < -1 || pan > 1) {
            return (void)js::fail<js::RangeError>("setPan: the pan goes from -1 to 1");
        }

        MIX_Track *played = track();
        if (played != nullptr) {
            MIX_StereoGains gains = stereoOf((float)pan);
            MIX_SetTrackStereo(played, &gains);
        }
    }

    /**
     * voice.setPitch(r): the speed ratio.
     */
    JS_EXPORT(setPitch) void setPitch(double pitch) {
        if (pitch < PITCH_MIN || pitch > PITCH_MAX) {
            return (void)js::fail<js::RangeError>("setPitch: the pitch goes from %g to %g", PITCH_MIN, PITCH_MAX);
        }

        MIX_Track *played = track();
        if (played != nullptr) {
            MIX_SetTrackFrequencyRatio(played, (float)pitch);
        }
    }

    /**
     * Dropped by the program: its track plays to its end, then is free.
     */
    ~Voice() {
        MIX_LockMixer(audio.mixer);
        VoiceSlot *played = ownSlot();
        if (played != nullptr) {
            played->held = false;
        }

        MIX_UnlockMixer(audio.mixer);
    }
};

// A sound of the program (JS class Sound).
class Sound {
    JS_CLASS(Sound);

public:
    MIX_Audio         *sound = nullptr;  // one reference, given back by the destructor

    JS_EXPORT(duration) double duration = -1;  // seconds; -1 when the file does not say

    /**
     * sound.play(options): a new voice playing it.
     */
    JS_EXPORT(play) js::Value play(js::Optional<PlayOptions> options) {
        PlayOptions settings = options.has() ? options.value() : PlayOptions();

        // the options in their ranges
        bool pitchValid = settings.pitch >= PITCH_MIN && settings.pitch <= PITCH_MAX;
        bool valid = settings.volume >= 0 && settings.pan >= -1 && settings.pan <= 1 && pitchValid;
        if (!valid) {
            return js::fail<js::RangeError>("play: volume 0 or more, pan -1 to 1, pitch %g to %g", PITCH_MIN,
                                            PITCH_MAX);
        }

        // its Voice object
        js::Created<Voice> created = js::create<Voice>();
        if (created.object == nullptr) {
            return js::Value();
        }

        // a track, the audio thread kept off the slots meanwhile
        MIX_LockMixer(audio.mixer);
        int index = freeSlot();
        if (index < 0) {
            MIX_UnlockMixer(audio.mixer);
            return js::fail("play: %d voices play already", MAX_VOICES);
        }

        VoiceSlot *slot = &audio.slots[index];
        slot->generation++;
        slot->held = true;
        slot->loop = settings.loop;
        created.object->slot = index;
        created.object->generation = slot->generation;

        // the sound on it, as asked
        MIX_SetTrackAudio(slot->track, sound);
        MIX_SetTrackGain(slot->track, (float)settings.volume);
        MIX_StereoGains gains = stereoOf((float)settings.pan);
        MIX_SetTrackStereo(slot->track, &gains);
        MIX_SetTrackFrequencyRatio(slot->track, (float)settings.pitch);

        // played now, or left to the audio thread until its time
        int64_t startFrame = frameOfTime(settings.at);
        bool isLater = startFrame > audio.mixedFrames.load();
        if (isLater) {
            slot->pending = true;
            slot->startFrame = startFrame;
        } else {
            startSlot(slot);
        }

        MIX_UnlockMixer(audio.mixer);
        return created.value;
    }

    /**
     * Gives back its reference: freed once no track plays it.
     */
    ~Sound() {
        MIX_DestroyAudio(sound);
    }
};

} // namespace api

namespace {

/**
 * newSound(bytes, options): a sound from the bytes of a WAV / OGG / MP3 /
 * FLAC file.
 */
js::Value newSoundFunction(js::Bytes file, js::Optional<api::SoundOptions> options) {
    bool stream = options.has() && options.value().stream;
    if (audio.mixer == nullptr) {
        return js::fail("newSound: no audio device");
    }

    // decoded at once from the bytes, or a copy of them that SDL3_mixer
    // reads while it plays (and frees with the sound)
    MIX_Audio *sound = nullptr;
    if (stream) {
        void *copy = SDL_malloc(file.size());
        memcpy(copy, file.data(), file.size());
        sound = MIX_LoadAudioNoCopy(audio.mixer, copy, file.size(), true);
    } else {
        SDL_IOStream *bytes = SDL_IOFromConstMem(file.data(), file.size());
        sound = MIX_LoadAudio_IO(audio.mixer, bytes, true, true);
    }

    if (sound == nullptr) {
        return js::fail("newSound: not a sound SDL_mixer reads (%s)", SDL_GetError());
    }

    // its JS object, with its duration
    js::Created<api::Sound> created = js::create<api::Sound>();
    if (created.object == nullptr) {
        MIX_DestroyAudio(sound);
        return js::Value();
    }

    created.object->sound = sound;
    Sint64 frames = MIX_GetAudioDuration(sound);
    if (frames >= 0) {
        created.object->duration = (double)MIX_AudioFramesToMS(sound, frames) / 1000.0;
    }

    return created.value;
}

/**
 * setVolume(v): the volume of everything.
 */
void setVolumeFunction(double volume) {
    if (volume < 0) {
        return (void)js::fail<js::RangeError>("setVolume: the volume must be 0 or more");
    }

    if (audio.mixer != nullptr) {
        MIX_SetMixerGain(audio.mixer, (float)volume * AUDIO_HEADROOM);
    }
}

/**
 * time(): the clock of the mix, seconds since the device opened.
 */
double timeFunction() {
    int rate = audio.clockRate.load();
    if (rate == 0) {
        return 0;
    }

    return (double)audio.mixedFrames.load() / rate;
}

/**
 * On the audio thread, the mixer locked, after a block of 'frames' that
 * brought the clock to 'mixed': starts the plays pending whose time is
 * closer to the next block's start than to the one after (the next block
 * taken as long as this one), late ones included.
 */
void startDueVoices(int64_t mixed, int frames) {
    int64_t horizon = mixed + frames / 2;

    for (int i = 0; i < audio.slotCount; i++) {
        VoiceSlot *slot = &audio.slots[i];
        bool isDue = slot->pending && slot->startFrame < horizon;
        if (isDue) {
            slot->pending = false;
            startSlot(slot);
        }
    }
}

/**
 * MIX_PostMixCallback, on the audio thread, the mixer locked: the whole
 * mix, 'samples' floats of 'spec', brought back up and limited before the
 * device (its rate read here, the limiter set for it the first time or when
 * it changes); then the clock moved on, the plays due started.
 */
void SDLCALL limitMix(void *, MIX_Mixer *, const SDL_AudioSpec *spec, float *pcm, int samples) {
    if (audio.limiter.sampleRate != spec->freq) {
        initLimiter(&audio.limiter, spec->freq);
    }

    int frames = samples / spec->channels;
    limitSamples(&audio.limiter, pcm, frames, spec->channels);

    // the clock, then what must sound from the next block
    int64_t mixed = audio.mixedFrames.load() + frames;
    audio.mixedFrames.store(mixed);
    audio.clockRate.store(spec->freq);
    startDueVoices(mixed, frames);
}

} // namespace

/**
 * The "qjsfx/audio" module.
 */
JS_MODULE(audio, module) {
    JS_FUNCTION_AS(module, newSoundFunction, "newSound");
    JS_FUNCTION_AS(module, setVolumeFunction, "setVolume");
    JS_FUNCTION_AS(module, timeFunction, "time");
    JS_ADD_CLASS(module, api::Sound);
    JS_ADD_CLASS(module, api::Voice);
}

/**
 * The device and the mixer.
 */
bool startAudio() {
    // SDL's audio, then SDL3_mixer, then the default device
    bool started = SDL_InitSubSystem(SDL_INIT_AUDIO) && MIX_Init();
    if (started) {
        audio.mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
    }

    if (audio.mixer == nullptr) {
        fprintf(stderr, "qjsfx-run: no sound: %s\n", SDL_GetError());
        return false;
    }

    // the clock's rate, known before the first block (time() is 0 till then)
    SDL_AudioSpec spec;
    if (MIX_GetMixerFormat(audio.mixer, &spec)) {
        audio.clockRate.store(spec.freq);
    }

    // the mix with its room, brought back up through the limiter
    MIX_SetMixerGain(audio.mixer, AUDIO_HEADROOM);
    MIX_SetPostMixCallback(audio.mixer, &limitMix, nullptr);
    return true;
}

/**
 * Closes the mixer and the device.
 */
void stopAudio() {
    if (audio.mixer != nullptr) {
        MIX_DestroyMixer(audio.mixer);
        audio.mixer = nullptr;
    }

    MIX_Quit();
}

/**
 * The start of a run.
 */
void beginAudioRun() {
    if (audio.mixer != nullptr) {
        MIX_SetMixerGain(audio.mixer, AUDIO_HEADROOM);
    }
}

/**
 * The end of a run: its tracks stopped and freed (the Voice and Sound
 * objects are gone with the runtime).
 */
void endAudioRun() {
    if (audio.mixer == nullptr) {
        return;
    }

    // the audio thread kept off the slots while they go
    MIX_LockMixer(audio.mixer);
    for (int i = 0; i < audio.slotCount; i++) {
        MIX_StopTrack(audio.slots[i].track, 0);
        MIX_DestroyTrack(audio.slots[i].track);
    }

    audio.slotCount = 0;
    MIX_UnlockMixer(audio.mixer);
}

/**
 * Registers the module.
 */
void registerAudioModule() {
    rt::registerNativeModule("qjsfx/audio", &jsNewModule_audio);
}

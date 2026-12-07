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
//   up through a limiter (audio_limiter.h) before the device.

#include "audio_module.h"
#include "audio_limiter.h"

#include <stdio.h>
#include <string.h>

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

// A track of the pool.
struct VoiceSlot {
    MIX_Track         *track;          // owned (MIX_DestroyTrack at the end of the run)
    uint32_t           generation;     // counts the plays of the track: a Voice knows its own
    bool               held;           // a Voice object of the program holds it
};

// The audio of qjsfx-run.
struct Audio {
    MIX_Mixer         *mixer;          // nullptr: no audio device
    VoiceSlot          slots[MAX_VOICES];  // the tracks made in this run
    int                slotCount;      // how many
    Limiter            limiter;        // the audio thread's (the post-mix callback)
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
 * A slot for a new play: one no Voice holds and silent, else a new one.
 * -1 when MAX_VOICES play.
 */
int freeSlot() {
    // a track free again
    for (int i = 0; i < audio.slotCount; i++) {
        VoiceSlot *slot = &audio.slots[i];
        if (!slot->held && !MIX_TrackPlaying(slot->track)) {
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
    audio.slotCount++;
    return audio.slotCount - 1;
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
};
JS_STRUCT(PlayOptions, volume, pan, pitch, loop);

// A play of a sound (JS class Voice).
class Voice {
    JS_CLASS(Voice);

public:
    int                slot = -1;       // its track among audio.slots
    uint32_t           generation = 0;  // the play of that track it is

    /**
     * The track of this play, or nullptr when it is no longer this play's.
     */
    MIX_Track *track() const {
        bool owns = slot >= 0 && slot < audio.slotCount && audio.slots[slot].generation == generation;
        return owns ? audio.slots[slot].track : nullptr;
    }

    /**
     * voice.stop(): silent at once.
     */
    JS_EXPORT(stop) void stop() {
        MIX_Track *played = track();
        if (played != nullptr) {
            MIX_StopTrack(played, 0);
        }
    }

    /**
     * voice.isPlaying(): true until it ends or is stopped.
     */
    JS_EXPORT(isPlaying) bool isPlaying() {
        MIX_Track *played = track();
        return played != nullptr && MIX_TrackPlaying(played);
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
        if (track() != nullptr) {
            audio.slots[slot].held = false;
        }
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

        // a track
        int index = freeSlot();
        if (index < 0) {
            return js::fail("play: %d voices play already", MAX_VOICES);
        }

        // its Voice object
        js::Created<Voice> created = js::create<Voice>();
        if (created.object == nullptr) {
            return js::Value();
        }

        VoiceSlot *slot = &audio.slots[index];
        slot->generation++;
        slot->held = true;
        created.object->slot = index;
        created.object->generation = slot->generation;

        // the sound on it, as asked, then played (loops -1: for ever)
        MIX_SetTrackAudio(slot->track, sound);
        MIX_SetTrackGain(slot->track, (float)settings.volume);
        MIX_StereoGains gains = stereoOf((float)settings.pan);
        MIX_SetTrackStereo(slot->track, &gains);
        MIX_SetTrackFrequencyRatio(slot->track, (float)settings.pitch);

        SDL_PropertiesID playOptions = SDL_CreateProperties();
        SDL_SetNumberProperty(playOptions, MIX_PROP_PLAY_LOOPS_NUMBER, settings.loop ? -1 : 0);
        MIX_PlayTrack(slot->track, playOptions);
        SDL_DestroyProperties(playOptions);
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
 * MIX_PostMixCallback, on the audio thread: the whole mix, 'samples' floats
 * of 'spec', brought back up and limited before the device (its rate read
 * here, the limiter set for it the first time or when it changes).
 */
void SDLCALL limitMix(void *, MIX_Mixer *, const SDL_AudioSpec *spec, float *pcm, int samples) {
    if (audio.limiter.sampleRate != spec->freq) {
        initLimiter(&audio.limiter, spec->freq);
    }

    int frames = samples / spec->channels;
    limitSamples(&audio.limiter, pcm, frames, spec->channels);
}

} // namespace

/**
 * The "qjsfx/audio" module.
 */
JS_MODULE(audio, module) {
    JS_FUNCTION_AS(module, newSoundFunction, "newSound");
    JS_FUNCTION_AS(module, setVolumeFunction, "setVolume");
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
    for (int i = 0; i < audio.slotCount; i++) {
        MIX_StopTrack(audio.slots[i].track, 0);
        MIX_DestroyTrack(audio.slots[i].track);
    }

    audio.slotCount = 0;
}

/**
 * Registers the module.
 */
void registerAudioModule() {
    rt::registerNativeModule("qjsfx/audio", &jsNewModule_audio);
}

// Prisme: the caustics of pastel water, the light on the floor of a pool.
//
// The surface is five long waves and the rings of the last click; a curved
// surface bends the rays of the sun, and the light a point of the floor gets
// is 1 / the area its rays cover: the determinant of the mapping
// p -> p + k * slope(p), from the curvature of the surface,
//   area = 1 + k (xx + yy) + k^2 (xx yy - xy^2)
// (xx, yy, xy: its second derivatives, by finite differences here). Where
// the area goes through 0 the rays cross: bright thin lines. Each color has
// its own k (water bends blue more than red): rainbow edges.
//
// params[0]: time (s), mouse x, mouse y (pixels), mouse down (0 / 1)
// params[1]: the last click x, y (pixels), seconds since it
// params[3]: depth, iridescence, swell, brightness (the demo's sliders)

// The grid the waves are measured in: a cell, pixels.
const CELL: f32 = 8.0;

// One wave: its height at p (cells) and time t; 'angle' the direction it
// goes (radians), 'waveLength' (cells), 'speed' (cells a second).
fn wave(p: vec2f, t: f32, angle: f32, waveLength: f32, speed: f32, height: f32) -> f32 {
    let direction = vec2f(cos(angle), sin(angle));
    let number = 6.2831853 / waveLength;
    return height * sin(number * (dot(direction, p) - speed * t));
}

// The rings of a click at 'center' (cells), 'age' seconds old: a wave going
// out, fading with time and distance.
fn ripple(p: vec2f, center: vec2f, age: f32) -> f32 {
    let away = length(p - center);
    let front = age * 18.0;
    let envelope = exp(-age * 0.8) * exp(-pow((away - front) / 9.0, 2.0));
    return 2.5 * envelope * sin((away - front) * 0.7);
}

// The height of the surface at p (cells).
fn surface(p: vec2f) -> f32 {
    let t = params[0].x;
    let swell = params[3].z;
    var h = wave(p, t, 0.17, 27.0, 7.0, 2.2) + wave(p, t, 1.31, 22.0, 6.0, 1.7)
          + wave(p, t, 2.44, 32.0, 8.0, 2.4) + wave(p, t, 3.84, 19.0, 5.0, 1.3)
          + wave(p, t, 5.24, 24.0, 6.0, 1.9);
    h = h * swell;

    // the rings of the last click
    let click = params[1].xy / CELL;
    let age = params[1].z;
    return h + ripple(p, click, age);
}

// The light of rays covering 'area': a soft glow where they gather a
// little, a bright core where they gather most.
fn lightOf(area: f32) -> f32 {
    let light = 1.0 / max(abs(area), 0.03);
    let glow = max(light - 2.5, 0.0) * 0.02;
    let core = max(light - 7.0, 0.0) * 0.045;
    return glow + core;
}

fn effect(color: vec4f, uv: vec2f, pixel: vec2f) -> vec4f {
    // the curvature of the surface here, by finite differences over half a
    // cell
    let p = pixel / CELL;
    let e = 0.5;
    let middle = surface(p);
    let xx = (surface(p + vec2f(e, 0.0)) + surface(p - vec2f(e, 0.0)) - 2.0 * middle) / (e * e);
    let yy = (surface(p + vec2f(0.0, e)) + surface(p - vec2f(0.0, e)) - 2.0 * middle) / (e * e);
    let xy = (surface(p + vec2f(e, e)) + surface(p - vec2f(e, e))
              - surface(p + vec2f(e, -e)) - surface(p - vec2f(e, -e))) / (4.0 * e * e);
    let trace = xx + yy;
    let curvature = xx * yy - xy * xy;

    // the area of the rays of each color, its focus a little apart
    let depth = 13.0 * params[3].x;
    let spread = params[3].y;
    let red = depth * (1.0 - spread);
    let blue = depth * (1.0 + spread);
    let areas = vec3f(1.0 + red * trace + red * red * curvature,
                      1.0 + depth * trace + depth * depth * curvature,
                      1.0 + blue * trace + blue * blue * curvature);
    let light = vec3f(lightOf(areas.x), lightOf(areas.y), lightOf(areas.z)) * params[3].w;

    // the pastel floor, cyan to pink, a little darker in the corners
    let across = pixel / screen;
    let ground = mix(vec3f(0.5, 0.84, 0.92), vec3f(0.86, 0.66, 0.9), across.x);
    let corner = length(across - 0.5);
    let shade = 1.0 - 0.25 * smoothstep(0.35, 0.75, corner);
    return vec4f(min(ground * shade + light, vec3f(1.0)), 1.0);
}

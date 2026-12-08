// Prisme: a synthwave landscape on an old cathode-ray screen. The scene: a
// striped sun going down behind purple mountains, a neon grid running to
// the horizon. The screen: curved glass, its colors a little apart (red and
// blue beams off the green one), scan lines, a band that rolls down, a
// flicker, dark corners.
//
// params[0]: time (s), mouse x, mouse y (pixels), mouse down (0 / 1)
// params[3]: speed, curvature, scan lines, colors apart

// A random number 0..1 for a point.
fn hash(p: vec2f) -> f32 {
    return fract(sin(dot(p, vec2f(12.9898, 78.233))) * 43758.5453);
}

// The scene at q (0..1 across the screen, y down).
fn scene(q: vec2f) -> vec3f {
    let t = params[0].x * params[3].x;
    let horizon = 0.58;

    // the sky: night purple to a hot pink at the horizon
    var color = mix(vec3f(0.08, 0.02, 0.2), vec3f(1.0, 0.25, 0.55), smoothstep(0.0, horizon, q.y));

    // the sun: a disc, yellow to pink, cut by stripes that widen downward
    let sunCenter = vec2f(0.5, horizon - 0.12);
    let toSun = (q - sunCenter) * vec2f(screen.x / screen.y, 1.0);
    let inSun = 1.0 - smoothstep(0.17, 0.175, length(toSun));
    let sunColor = mix(vec3f(1.0, 0.95, 0.35), vec3f(1.0, 0.3, 0.6), smoothstep(-0.17, 0.17, toSun.y));
    let stripe = step(0.0, toSun.y) * step(0.5, fract((toSun.y + t * 0.01) * 22.0)) * smoothstep(0.0, 0.17, toSun.y);
    color = mix(color, sunColor, inSun * (1.0 - stripe));

    // the mountains: two ridges of sines, the near one darker
    let far = horizon - 0.06 - 0.05 * abs(sin(q.x * 9.0)) - 0.03 * sin(q.x * 23.0 + 1.0);
    let near = horizon - 0.02 - 0.04 * abs(sin(q.x * 5.0 + 2.0)) - 0.02 * sin(q.x * 31.0);
    color = mix(color, vec3f(0.3, 0.05, 0.4), step(far, q.y));
    color = mix(color, vec3f(0.12, 0.02, 0.2), step(near, q.y));

    // below the horizon: the ground, and its grid in perspective, running
    // toward the viewer
    if (q.y > horizon) {
        let below = q.y - horizon;
        let depth = 0.08 / below;
        let ground = vec2f((q.x - 0.5) * depth * 4.0, depth + t * 0.8);
        let cell = abs(fract(ground) - 0.5);
        let line = 1.0 - smoothstep(0.0, 0.04 * depth + 0.01, min(cell.x, cell.y));
        let fade = smoothstep(0.0, 0.25, below);
        color = vec3f(0.05, 0.0, 0.1) + vec3f(1.0, 0.2, 0.9) * line * fade + vec3f(0.6, 0.1, 0.5) * line * (1.0 - fade) * 0.5;
    }

    return color;
}

fn effect(color: vec4f, uv: vec2f, pixel: vec2f) -> vec4f {
    let t = params[0].x;

    // the curved glass: the point pushed outward, more toward the corners
    var q = pixel / screen;
    let centered = q * 2.0 - 1.0;
    let bend = params[3].y;
    let curved = centered * (1.0 + bend * dot(centered, centered) * 0.15);
    q = curved * 0.5 + 0.5;
    let outside = q.x < 0.0 || q.x > 1.0 || q.y < 0.0 || q.y > 1.0;
    if (outside) {
        return vec4f(0.0, 0.0, 0.0, 1.0);
    }

    // the three beams, a little apart
    let apart = vec2f(params[3].w * 0.004, 0.0);
    let red = scene(q + apart).r;
    let green = scene(q).g;
    let blue = scene(q - apart).b;
    var shown = vec3f(red, green, blue);

    // the scan lines, the rolling band, the flicker, the grain
    let lines = 1.0 - params[3].z * 0.35 * (0.5 + 0.5 * sin(pixel.y * 3.14159));
    let band = 1.0 + 0.08 * smoothstep(0.0, 0.05, fract(q.y - t * 0.15)) * (1.0 - smoothstep(0.05, 0.12, fract(q.y - t * 0.15)));
    let flicker = 0.97 + 0.03 * sin(t * 60.0);
    let grain = (hash(pixel + vec2f(t * 37.0, t * 11.0)) - 0.5) * 0.06;
    shown = shown * lines * band * flicker + vec3f(grain);

    // dark corners
    let corner = 1.0 - smoothstep(0.6, 1.4, length(curved));
    return vec4f(clamp(shown * corner, vec3f(0.0), vec3f(1.0)), 1.0);
}

// Prisme: an aurora over a lake. Curtains of light wave in a starry night
// sky; their folds are value noise (random numbers on a grid, blended
// smoothly between its points, several sizes added: "fbm"). Below the
// horizon, the lake reflects the sky, rippled.
//
// params[0]: time (s), mouse x, mouse y (pixels), mouse down (0 / 1)
// params[3]: speed, brightness, the colors' shift, the horizon's height

// A random number 0..1 for a point of the grid.
fn hash(p: vec2f) -> f32 {
    return fract(sin(dot(p, vec2f(127.1, 311.7))) * 43758.5453);
}

// Value noise: the random numbers of the four corners around p, blended
// smoothly.
fn noise(p: vec2f) -> f32 {
    let corner = floor(p);
    let inside = fract(p);
    let ease = inside * inside * (3.0 - 2.0 * inside);
    let a = hash(corner);
    let b = hash(corner + vec2f(1.0, 0.0));
    let c = hash(corner + vec2f(0.0, 1.0));
    let d = hash(corner + vec2f(1.0, 1.0));
    return mix(mix(a, b, ease.x), mix(c, d, ease.x), ease.y);
}

// Four sizes of noise added, each half the one before.
fn fbm(p: vec2f) -> f32 {
    var sum = 0.0;
    var amplitude = 0.5;
    var point = p;
    for (var i = 0; i < 4; i++) {
        sum += amplitude * noise(point);
        point = point * 2.03 + vec2f(1.7, 9.2);
        amplitude *= 0.5;
    }

    return sum;
}

// The color of the aurora at a height 0..1 of its curtain: green at the
// bottom, pink at the top, turned by 'shift'.
fn auroraColor(height: f32, shift: f32) -> vec3f {
    let green = vec3f(0.2, 1.0, 0.55);
    let pink = vec3f(0.95, 0.35, 0.85);
    let blue = vec3f(0.3, 0.5, 1.0);
    let base = mix(green, pink, clamp(height, 0.0, 1.0));
    return mix(base, blue, shift * (1.0 - height));
}

// The night sky at a point (x across 0..1, y up from the horizon 0..1).
fn sky(x: f32, y: f32, aspect: f32) -> vec3f {
    let t = params[0].x * params[3].x;
    let shift = params[3].z;

    // the dark sky and its stars, twinkling
    var color = mix(vec3f(0.02, 0.04, 0.1), vec3f(0.0, 0.0, 0.03), y);
    let star = hash(floor(vec2f(x * aspect, y) * 300.0));
    let twinkle = 0.6 + 0.4 * sin(t * 3.0 + star * 50.0);
    color += vec3f(step(0.997, star) * twinkle);

    // three curtains, each its own line in the sky, folded by noise
    for (var i = 0; i < 3; i++) {
        let n = f32(i);
        let line = 0.35 + 0.15 * n + 0.18 * (fbm(vec2f(x * 2.0 + n * 3.1, t * 0.08 + n)) - 0.5);
        let above = y - line;
        let curtain = exp(-max(above, 0.0) * (6.0 - n)) * smoothstep(-0.04, 0.0, above);
        let rays = 0.5 + 0.5 * fbm(vec2f(x * 30.0 + n * 7.0, t * 0.5 + n * 2.0));
        let strength = curtain * rays * (0.8 - 0.2 * n);
        color += auroraColor(above * 3.0, shift) * strength;
    }

    return color * params[3].y;
}

fn effect(color: vec4f, uv: vec2f, pixel: vec2f) -> vec4f {
    let t = params[0].x * params[3].x;
    let horizon = params[3].w;
    let aspect = screen.x / screen.y;
    let x = pixel.x / screen.x;
    let y = 1.0 - pixel.y / screen.y;

    // above the horizon: the sky
    if (y >= horizon) {
        let shown = sky(x, (y - horizon) / (1.0 - horizon), aspect);
        return vec4f(min(shown, vec3f(1.0)), 1.0);
    }

    // below: the lake, the sky upside down, rippled, darker
    let depth = (horizon - y) / horizon;
    let ripple = 0.004 * sin(depth * 120.0 - t * 2.0) * (1.0 - depth);
    let mirrored = sky(x + ripple, (horizon - y) / (1.0 - horizon) * 0.8, aspect);
    let water = mirrored * (0.55 - 0.35 * depth) + vec3f(0.0, 0.01, 0.03);
    return vec4f(min(water, vec3f(1.0)), 1.0);
}

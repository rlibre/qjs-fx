// Prisme: a lava lamp. Blobs of wax drift up and down and melt into each
// other ("metaballs"): each blob makes a field that falls off with the
// distance, the fields add up, and the wax is where their sum passes 1. The
// mouse is a hot blob of its own.
//
// params[0]: time (s), mouse x, mouse y (pixels), mouse down (0 / 1)
// params[3]: speed, size of the blobs, glow, palette (0..3)

// The field of a blob of radius 'radius' at 'center' at p: 1 on its edge,
// more inside.
fn blobField(p: vec2f, center: vec2f, radius: f32) -> f32 {
    let offset = p - center;
    return radius * radius / max(dot(offset, offset), 0.00001);
}

// The colors of a palette: the cold wax, the hot wax, the liquid around.
fn palette(index: f32) -> array<vec3f, 3> {
    if (index < 0.5) {
        return array<vec3f, 3>(vec3f(1.0, 0.3, 0.45), vec3f(1.0, 0.85, 0.35), vec3f(0.12, 0.03, 0.18));
    }

    if (index < 1.5) {
        return array<vec3f, 3>(vec3f(0.2, 0.5, 1.0), vec3f(0.5, 1.0, 0.95), vec3f(0.02, 0.05, 0.15));
    }

    if (index < 2.5) {
        return array<vec3f, 3>(vec3f(0.55, 1.0, 0.3), vec3f(1.0, 1.0, 0.5), vec3f(0.03, 0.1, 0.05));
    }

    return array<vec3f, 3>(vec3f(0.85, 0.35, 1.0), vec3f(0.4, 0.9, 1.0), vec3f(0.08, 0.02, 0.15));
}

fn effect(color: vec4f, uv: vec2f, pixel: vec2f) -> vec4f {
    let t = params[0].x * params[3].x;
    let size = params[3].y;

    // the point, the screen's height from -0.5 to 0.5, its width with the
    // same unit
    let p = (pixel - screen * 0.5) / screen.y;
    let halfWidth = screen.x / screen.y * 0.5;

    // the blobs: each its own slow path, up and down the lamp, a little
    // sideways, near enough to meet and melt into each other
    var field = 0.0;
    for (var i = 0; i < 9; i++) {
        let n = f32(i);
        let x = sin(t * (0.13 + 0.03 * n) + n * 2.1) * 0.45;
        let y = sin(t * (0.21 + 0.05 * n) + n * 1.3) * 0.4;
        let radius = (0.09 + 0.04 * sin(n * 3.7 + 1.0)) * size;
        field += blobField(p, vec2f(x, y), radius);
    }

    // the mouse's hot blob, bigger while pressed
    let mouse = (params[0].yz - screen * 0.5) / screen.y;
    let mouseRadius = select(0.06, 0.1, params[0].w > 0.5) * size;
    field += blobField(p, mouse, mouseRadius);

    // the wax: hotter toward the inside of a blob; a glow around it
    let colors = palette(params[3].w);
    let inside = smoothstep(0.95, 1.05, field);
    let heat = clamp((field - 1.0) * 0.35, 0.0, 1.0);
    let wax = mix(colors[0], colors[1], heat);
    let glow = colors[0] * smoothstep(0.3, 1.0, field) * params[3].z * 0.6;

    // the liquid: darker at the bottom, the lamp's light at the top
    let height = pixel.y / screen.y;
    let liquid = colors[2] * (1.4 - height) + glow;

    // a highlight along the left of the glass
    let edge = abs(p.x / halfWidth);
    let shine = smoothstep(0.7, 0.95, edge) * 0.08;
    let shown = mix(liquid, wax, inside) + vec3f(shine);
    return vec4f(min(shown, vec3f(1.0)), 1.0);
}

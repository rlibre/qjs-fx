// Prisme: a kaleidoscope of the banner of qjsfx. Around the middle of the
// screen, the angle of each pixel is folded into one slice that mirrors its
// neighbors; the image (the one being drawn, read by texel()) is read there,
// turning. The mouse moves through the image; a click sends a ripple out.
//
// params[0]: time (s), mouse x, mouse y (pixels), mouse down (0 / 1)
// params[1]: the last click x, y (pixels), seconds since it
// params[3]: slices, speed, zoom, colors' boost

const TAU: f32 = 6.2831853;

fn effect(color: vec4f, uv: vec2f, pixel: vec2f) -> vec4f {
    let t = params[0].x * params[3].y;
    let slices = max(floor(params[3].x), 2.0);

    // the point from the middle, the screen's height a unit
    var p = (pixel - screen * 0.5) / screen.y;

    // the ripple of the last click: the points pushed out along a ring
    let click = (params[1].xy - screen * 0.5) / screen.y;
    let age = params[1].z;
    let fromClick = p - click;
    let away = length(fromClick);
    let front = age * 0.6;
    let push = 0.03 * exp(-age * 1.2) * exp(-pow((away - front) * 12.0, 2.0)) * sin((away - front) * 60.0);
    p += normalize(fromClick + vec2f(0.00001)) * push;

    // its angle folded into one slice, mirrored every other slice
    let radius = length(p);
    let slice = TAU / slices;
    var angle = atan2(p.y, p.x) + t * 0.2;
    angle = abs(fract(angle / slice) - 0.5) * slice;

    // where it reads the image: turning, moved by the mouse, zoomed
    let mouse = params[0].yz / screen - 0.5;
    let zoom = params[3].z;
    let folded = vec2f(cos(angle), sin(angle)) * radius / zoom;
    let lookup = folded + vec2f(0.5 + mouse.x * 0.6 + 0.1 * sin(t * 0.3), 0.5 + mouse.y * 0.6);

    // mirrored at the edges of the image (its sampler clamps)
    let mirrored = abs(fract(lookup * 0.5) * 2.0 - 1.0);
    let seen = texel(mirrored).rgb;

    // the colors pushed a little, a soft dark ring round the edge
    let boost = params[3].w;
    let vivid = mix(vec3f(dot(seen, vec3f(0.33))), seen, 1.0 + boost);
    let ring = 1.0 - 0.5 * smoothstep(0.45, 0.9, radius);
    return vec4f(clamp(vivid * ring, vec3f(0.0), vec3f(1.0)), 1.0);
}

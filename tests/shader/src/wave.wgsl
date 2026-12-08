// A wave over what is drawn (tests/shader): its strength in params[0].x,
// the image being drawn read a little aside, an image given added.
fn effect(color: vec4f, uv: vec2f, pixel: vec2f) -> vec4f {
    let strength = params[0].x;
    let moved = texel(uv + vec2f(sin(uv.y * 20.0) * 0.01 * strength, 0.0));
    let given = image0(uv);
    return color * moved * given + vec4f(pixel / screen, 0.0, 0.0) * 0.0;
}

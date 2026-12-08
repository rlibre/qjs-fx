// Prisme: ray tracing, balls that bounce on a checkered floor.
//
// For each pixel a ray leaves the camera; it hits the nearest ball or the
// floor, takes the light of the sun there (in shadow when another ball is in
// the way), and bounces off it as a mirror would, up to three times: the
// balls reflect each other and the floor. A pastel sky all round.
//
// params[0]: time (s), mouse x, mouse y (pixels), mouse down (0 / 1)
// params[2]: the camera's turn and height (radians)
// params[3]: how high the balls bounce, how shiny they are, the sun's height

// What a ray hits: how far, the normal there, its material (0 nothing,
// 1 the floor, 2.. the balls).
struct Hit {
    distance: f32,
    normal: vec3f,
    material: i32,
};

// The direction the sunlight comes from.
fn sunDirection() -> vec3f {
    let height = params[3].z;
    return normalize(vec3f(0.6, height, 0.4));
}

// A ball of the scene: its center (bouncing), 'number' 0..4.
fn ballCenter(number: i32) -> vec3f {
    let t = params[0].x;
    let bounce = params[3].x;
    let n = f32(number);
    let around = n * 1.2566 + t * 0.15;
    let radius = ballRadius(number);
    let place = vec2f(cos(around), sin(around)) * select(2.4, 0.0, number == 0);
    let jump = abs(sin(t * (1.6 + 0.3 * n) + n * 1.7)) * bounce * (1.0 + 0.4 * n);
    return vec3f(place.x, radius + jump, place.y);
}

// The radius of a ball.
fn ballRadius(number: i32) -> f32 {
    return select(0.55 + 0.08 * f32(number), 1.0, number == 0);
}

// The color of a ball.
fn ballColor(number: i32) -> vec3f {
    switch (number) {
        case 0: {
            return vec3f(0.95, 0.95, 1.0);
        }
        case 1: {
            return vec3f(1.0, 0.45, 0.5);
        }
        case 2: {
            return vec3f(0.35, 0.9, 0.75);
        }
        case 3: {
            return vec3f(1.0, 0.8, 0.3);
        }
        default: {
            return vec3f(0.65, 0.5, 1.0);
        }
    }
}

// How far along the ray (origin, direction) it meets the ball 'number';
// -1 when it does not.
fn hitBall(origin: vec3f, direction: vec3f, number: i32) -> f32 {
    let toOrigin = origin - ballCenter(number);
    let radius = ballRadius(number);
    let b = dot(toOrigin, direction);
    let c = dot(toOrigin, toOrigin) - radius * radius;
    let h = b * b - c;
    if (h < 0.0) {
        return -1.0;
    }

    return -b - sqrt(h);
}

// The nearest thing the ray meets.
fn trace(origin: vec3f, direction: vec3f) -> Hit {
    var hit = Hit(1e9, vec3f(0.0), 0);

    // the floor, y = 0
    if (direction.y < -0.0001) {
        let along = -origin.y / direction.y;
        if (along > 0.0) {
            hit = Hit(along, vec3f(0.0, 1.0, 0.0), 1);
        }
    }

    // the balls
    for (var number = 0; number < 5; number++) {
        let along = hitBall(origin, direction, number);
        if (along > 0.0 && along < hit.distance) {
            let point = origin + direction * along;
            hit = Hit(along, normalize(point - ballCenter(number)), 2 + number);
        }
    }

    return hit;
}

// The sky in a direction: pastel, the sun's glow.
fn sky(direction: vec3f) -> vec3f {
    let up = clamp(direction.y, 0.0, 1.0);
    let color = mix(vec3f(1.0, 0.82, 0.88), vec3f(0.45, 0.6, 0.95), pow(up, 0.6));
    let sun = pow(max(dot(direction, sunDirection()), 0.0), 200.0);
    return color + vec3f(1.0, 0.9, 0.7) * sun;
}

fn effect(color: vec4f, uv: vec2f, pixel: vec2f) -> vec4f {
    // the camera, turning around the middle of the scene
    let turn = params[2].x;
    let height = params[2].y;
    let focus = vec3f(0.0, 0.8, 0.0);
    let eye = focus + 8.0 * vec3f(cos(height) * sin(turn), sin(height), cos(height) * cos(turn));
    let forward = normalize(focus - eye);
    let right = normalize(cross(forward, vec3f(0.0, 1.0, 0.0)));
    let up = cross(right, forward);

    // the ray of this pixel
    let place = (pixel - screen * 0.5) / screen.y * vec2f(1.0, -1.0);
    var origin = eye;
    var direction = normalize(forward * 1.5 + right * place.x + up * place.y);

    // up to three bounces, each adding its light, weighted by the shine of
    // what it bounced off
    let shine = params[3].y;
    var light = vec3f(0.0);
    var weight = 1.0;

    for (var bounce = 0; bounce < 3; bounce++) {
        let hit = trace(origin, direction);
        if (hit.material == 0) {
            light += weight * sky(direction);
            break;
        }

        // the point, its color: a checker for the floor, faded far away
        let point = origin + direction * hit.distance;
        var base = vec3f(0.0);
        var mirror = shine;
        if (hit.material == 1) {
            let square = (i32(floor(point.x)) + i32(floor(point.z))) & 1;
            base = select(vec3f(0.98, 0.9, 0.95), vec3f(0.55, 0.7, 0.95), square == 1);
            mirror = 0.2;
        } else {
            let number = hit.material - 2;
            base = ballColor(number);
            mirror = select(shine, 0.9, number == 0);
        }

        // the sun on it: lit, or in the shadow of a ball
        let sun = sunDirection();
        let lit = max(dot(hit.normal, sun), 0.0);
        let blocker = trace(point + hit.normal * 0.001, sun);
        let shadow = select(1.0, 0.35, blocker.material >= 2);
        let glint = pow(max(dot(reflect(-sun, hit.normal), -direction), 0.0), 60.0);
        var seen = base * (0.25 + 0.75 * lit * shadow) + vec3f(glint * shadow);

        // the floor fades into the sky far away
        if (hit.material == 1) {
            let fog = 1.0 - exp(-hit.distance * 0.04);
            seen = mix(seen, sky(direction), fog);
        }

        // what it shows, what it reflects
        light += weight * (1.0 - mirror) * seen;
        weight *= mirror;
        origin = point + hit.normal * 0.001;
        direction = reflect(direction, hit.normal);
        if (bounce == 2) {
            light += weight * sky(direction);
        }
    }

    return vec4f(min(light, vec3f(1.0)), 1.0);
}

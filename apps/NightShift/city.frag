#version 330 core
in VS_OUT {
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoords;
} surface;

struct Material {
    vec3 ambient;
    sampler2D emission;
};
struct Sun {
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
};
uniform Material material;
uniform Sun directionalLights[1];
uniform vec3 viewPos;
out vec4 FragColor;

void main() {
    vec3 p = surface.FragPos;
    vec3 ray = normalize(p - viewPos);
    vec3 horizon = vec3(.87, .31, .46);
    vec3 sky = mix(horizon, vec3(.095,.06,.24), smoothstep(-.05,.26,ray.y));
    if (p.z < -535. || abs(p.x) > 340. || abs(p.y) > 270.) {
        float sun = length(ray.xy - vec2(0., .072));
        sky += vec3(.19,.12,.02) * exp(-sun*8.);
        if (sun < .088 && (ray.y > .075 || fract(ray.y*75.) > .2))
            sky = mix(vec3(1.,.45,.21),vec3(1.,.96,.6),ray.y*6.);
        FragColor = vec4(sky, 1.);
        return;
    }

    Sun light = directionalLights[0];
    vec3 normal = normalize(surface.Normal);
    float diffuse = max(dot(normal, -light.direction), 0.);
    vec3 color = material.ambient * (light.ambient + diffuse * light.diffuse);
    color += texture(material.emission, surface.TexCoords).rgb;

    // Apartment windows on the vertical faces beside the course.
    if (abs(p.x) > 6. && abs(normal.y) < .1) {
        vec2 grid = vec2(p.x + p.z, p.y) * vec2(1.35, 1.05);
        vec2 pane = abs(fract(grid) - .5);
        float seed = fract(sin(dot(floor(grid),vec2(12.3,48.2)))*527.5);
        if (pane.x < .28 && pane.y < .16 && seed > .54)
            color += mix(vec3(.24,.23,.7), vec3(.94,.49,.15), seed);
    }
    if (material.ambient.r > .6 && material.ambient.g < .1) {
        float stripe = step(.5, fract((p.x+p.y)*1.6));
        color *= .55 + stripe*.55;
    }
    float fog = smoothstep(13., 112., length(p - viewPos));
    FragColor = vec4(mix(color, sky, fog), 1.);
}

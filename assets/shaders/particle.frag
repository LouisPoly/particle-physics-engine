#version 450 core

in vec2 vUv;
in vec4 vColor;

out vec4 FragColor;

void main() {
    float dist = 2.0 * length(vUv - vec2(0.5));
    float alpha = 1.0 - smoothstep(0.35, 1.0, dist);
    if (alpha <= 0.01) {
        discard;
    }
    FragColor = vec4(vColor.rgb, vColor.a * alpha);
}

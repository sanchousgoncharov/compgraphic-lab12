#pragma once

const char* vs_source = R"(
#version 330 core
layout(location = 0) in vec3 pos;
layout(location = 1) in vec4 col;
layout(location = 2) in vec2 uv;
out vec4 vCol;
out vec2 vUv;
uniform mat4 affine;
uniform mat4 proj;
uniform mat4 scale;
void main() {
    vCol = col;
    vUv = uv;
    gl_Position = proj * affine * scale * vec4(pos, 1.0);
}
)";

const char* fs_col_source = R"(
#version 330 core
in vec4 vCol;
out vec4 f;
void main() {
    f = vCol;
}
)";

const char* fs_mix_col_source = R"(
#version 330 core
in vec4 vCol;
in vec2 vUv;
out vec4 f;
uniform sampler2D t1;
uniform float mixValue;
void main() {
    f = mix(vCol, texture(t1, vUv), mixValue);
}
)";

const char* fs_mix_tex_source = R"(
#version 330 core
in vec2 vUv;
out vec4 f;
uniform sampler2D t1;
uniform sampler2D t2;
uniform float mixValue;
void main() {
    f = mix(texture(t1, vUv), texture(t2, vUv), mixValue);
}
)";

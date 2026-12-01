#version 450

layout(location = 0) out vec2 outUV;
vec4 verts[6] = vec4[]
(
        vec4(-1.0f,-1.0f,0.0f,0.0f),
        vec4( 1.0f,-1.0f,1.0f,0.0f),
        vec4( 1.0f, 1.0f,1.0f,1.0f),
        vec4( 1.0f, 1.0f,1.0f,1.0f),
        vec4(-1.0f, 1.0f,0.0f,1.0f),
        vec4(-1.0f,-1.0f,0.0f,0.0f)
);

void main() {
    gl_Position = vec4(verts[gl_VertexIndex].xy, 0.0, 1.0);
    outUV = verts[gl_VertexIndex].zw;
}
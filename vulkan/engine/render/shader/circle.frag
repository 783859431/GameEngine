#version 450
layout(location = 0) in vec2 f_position;
layout(location = 1) in vec4 f_color;
layout(location = 2) in float f_thickness;
layout(location = 0) out vec4 fragColor;

void main()
{

    float radius = 1-f_thickness/2;
    vec2 w = f_position;
    float dw = length(w);
    float d = abs(dw - radius);
    fragColor = vec4(f_color.rgb, smoothstep(f_thickness, 0.0, d));

}

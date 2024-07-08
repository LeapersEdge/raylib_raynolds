#version 330

in vec3 vertexPosition;
in uint vertexColor;
in mat4 instance_transform;

out vec4 fragColor;

void main()
{
    float color_r = float((vertexColor>>24) & 0xFFu)/255.0f;
    float color_g = float((vertexColor>>16) & 0xFFu)/255.0f;
    float color_b = float((vertexColor>>8) & 0xFFu)/255.0f;
    float color_a = float(vertexColor & 0xFFu)/255.0f;
    fragColor = vec4(color_r, color_g, color_b, color_a);

    gl_Position = vec4(0.5f, 0.5f, 0.5f, 1.0f);
}


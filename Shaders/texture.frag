#version 330 core
in vec2 TexCoord;
out vec4 FragColor;

uniform sampler2D textureSampler;
uniform float alpha;

void main()
{
    vec4 texColor = texture(textureSampler, TexCoord);
    FragColor = vec4(texColor.rgb, texColor.a * alpha);
}
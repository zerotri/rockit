// language=glsl
auto vertShaderSource = u8R"---(
#version 330 core
in vec3 aPos;
in vec2 aTexCoord;

out vec2 TexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    TexCoord = aTexCoord;
    gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);
}
)---";

// language=glsl
auto fragShaderSource = u8R"---(
#version 330 core
in vec2 TexCoord;
out vec4 FragColor;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

uniform sampler2D ourTexture;

void main()
{
    FragColor = texture(ourTexture, TexCoord);
}
)---";

// language=glsl
auto vertShaderSourceNoTex = u8R"---(
#version 330 core
layout (location = 0) in vec3 aPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);
}
)---";

// language=glsl
auto fragShaderSourceNoTex = u8R"---(
#version 420 core
layout (location = 0) out vec4 FragColor;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    FragColor = vec4(1.0f, 1.0f, 1.0f, 0.5f);
}
)---";

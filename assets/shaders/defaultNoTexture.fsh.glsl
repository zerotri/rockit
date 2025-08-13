//#version 460 core
//#version 330 core
out vec4 FragColor; // layout(location = 0)

in vec4 VertexColor; // layout (location = 0)

uniform mat4 model; // layout(location = 0)
uniform mat4 view; // layout(location = 1)
uniform mat4 projection; // layout(location = 2)

void main()
{
    FragColor = VertexColor;
}
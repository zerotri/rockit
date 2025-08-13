//#version 460 core
//#version 330 core
in vec3 aPos; // layout (location = 0)
in vec4 aVertexColor; // layout (location = 1)

out vec4 VertexColor; // layout(location = 0)

uniform mat4 model; // layout(location = 0)
uniform mat4 view; // layout(location = 1)
uniform mat4 projection; // layout(location = 2)

void main()
{
    VertexColor = aVertexColor;
    gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);
}
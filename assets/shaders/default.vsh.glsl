layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;

out vec2 TexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    TexCoord = aTexCoord;
    gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);
}

//in vec3 aPos; // layout (location = 0)
//in vec2 aTexCoord; // layout (location = 1)
//in vec4 aVertexColor; // layout (location = 2)
//
//out vec2 TexCoord; // layout(location = 0)
//out vec4 VertexColor; // layout(location = 1)
//
//uniform mat4 model; // layout(location = 0)
//uniform mat4 view; // layout(location = 1)
//uniform mat4 projection; // layout(location = 2)
//
//void main()
//{
//    TexCoord = aTexCoord;
//    VertexColor = aVertexColor;
//    gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);
//}
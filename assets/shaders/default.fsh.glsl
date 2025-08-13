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

//in vec2 TexCoord; // layout (location = 0)
//in vec4 VertexColor; // layout (location = 1)
//
//out vec4 FragColor; // layout(location = 0)
//
//uniform mat4 model; // layout(location = 0)
//uniform mat4 view; // layout(location = 1)
//uniform mat4 projection; // layout(location = 2)
//
//uniform sampler2D ourTexture;
//
//void main()
//{
////    FragColor = vec4(1.0, 0.0, 0.0, 1.0);
//    FragColor = texture(ourTexture, TexCoord) * VertexColor;
//}
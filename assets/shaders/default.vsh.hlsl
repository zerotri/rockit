struct Input
{
    float3 aPos : TEXCOORD0;
    float2 aTexCoord : TEXCOORD1;
};

struct Output
{
    float2 TexCoord : TEXCOORD0;
    float4 Position : SV_Position;
};

Output main(Input input)
{
    Output output;
    output.TexCoord = input.aTexCoord;
    output.Position = float4(input.aPos, 1.0f);
    return output;
}
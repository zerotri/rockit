struct VsInput
{
    float3 Position : POSITION;
    float4 Color : COLOR0;
};

struct PsInput
{
    float4 Color : COLOR0;
    float4 Position : SV_Position;
};

static const float2 uViewportSize = float2(1280.0f, 720.0f);

PsInput vs_main(VsInput input)
{
    PsInput output;
    // Pack color to verify stable values
    output.Color = float4(input.Color.rgb, input.Color.a);

    // Convert pixel coords to NDC [-1, 1] using a default viewport size
    float2 ndc;
    ndc.x = (input.Position.x / uViewportSize.x) * 2.0f - 1.0f;
    ndc.y = 1.0f - (input.Position.y / uViewportSize.y) * 2.0f;

    output.Position = float4(ndc, input.Position.z, 1.0f);
    return output;
}

float4 fs_main(PsInput input) : SV_Target0
{
    return input.Color;
}
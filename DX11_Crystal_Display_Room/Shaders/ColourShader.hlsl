// Texture used by the pixel shader.
// This is supplied from C++ before each object is drawn.
Texture2D shaderTexture : register(t0);

// Sampler controls how the texture is read.
SamplerState SampleType : register(s0);

// Stores the world, view, and projection matrices.
// These are updated from C++ every frame.
cbuffer MatrixBuffer : register(b0)
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
};

// Stores basic directional light data.
// This is updated from C++ before drawing.
cbuffer LightBuffer : register(b1)
{
    float4 diffuseColour;
    float3 lightDirection;
    float padding;
};

// Stores effect data.
// time changes every frame.
// pulseEnabled is controlled with the Space key.
// isCrystalObject allows the pulse to affect only the crystal/display cubes.
cbuffer EffectBuffer : register(b2)
{
    float time;
    float pulseEnabled;
    float isCrystalObject;
    float effectPadding;
};

// Data received by the vertex shader from the vertex buffer.
struct VertexInputType
{
    float3 position : POSITION;
    float4 colour : COLOR;
    float3 normal : NORMAL;
    float2 tex : TEXCOORD0;
};

// Data sent from the vertex shader to the pixel shader.
struct PixelInputType
{
    float4 position : SV_POSITION;
    float4 colour : COLOR;
    float3 normal : NORMAL;
    float2 tex : TEXCOORD0;
};

// Vertex shader.
// Converts each vertex from model space into screen space.
// It also passes colour, normals, and texture coordinates to the pixel shader.
PixelInputType VSMain(VertexInputType input)
{
    PixelInputType output;

    output.position = float4(input.position, 1.0f);

    output.position = mul(output.position, worldMatrix);
    output.position = mul(output.position, viewMatrix);
    output.position = mul(output.position, projectionMatrix);

    // Transform the normal by the world matrix so rotating objects are lit correctly.
    output.normal = mul(input.normal, (float3x3) worldMatrix);
    output.normal = normalize(output.normal);

    output.colour = input.colour;
    output.tex = input.tex;

    return output;
}

// Pixel shader.
// Normal objects use texture, colour tint, and diffuse lighting.
// Crystal objects use a softer animated pulse when enabled.
float4 PSMain(PixelInputType input) : SV_TARGET
{
    // Sample the procedural texture.
    float4 textureColour = shaderTexture.Sample(SampleType, input.tex);

    // Normalise the surface normal.
    float3 normal = normalize(input.normal);

    // Calculate directional diffuse light.
    float lightIntensity = saturate(dot(normal, -lightDirection));

    // Ambient light stops surfaces from becoming fully black.
    float ambientStrength = 0.35f;

    // Keep lighting controlled.
    float lightingAmount = saturate(ambientStrength + (lightIntensity * 0.65f));

    // Base material colour.
    float4 baseColour = textureColour * input.colour;
    float4 finalColour = baseColour * diffuseColour * lightingAmount;

    // Softer crystal pulse effect.
    if (pulseEnabled > 0.5f && isCrystalObject > 0.5f)
    {
        // Slower wave. Lower values here make the pulse less aggressive.
        float pulseWave = (sin(time * 1.6f) + 1.0f) * 0.5f;

        // Softer crystal glow colours.
        float3 lowGlow = float3(0.0f, 0.35f, 0.75f);
        float3 highGlow = float3(0.35f, 0.95f, 1.0f);

        float3 pulseColour = lerp(lowGlow, highGlow, pulseWave);

        // Blend the glow into the existing cube colour instead of fully replacing it.
        // This keeps the pulse visible but less harsh on the eyes.
        finalColour.rgb = lerp(finalColour.rgb, pulseColour, 0.45f);
    }

    finalColour.rgb = saturate(finalColour.rgb);
    finalColour.a = 1.0f;

    return finalColour;
}
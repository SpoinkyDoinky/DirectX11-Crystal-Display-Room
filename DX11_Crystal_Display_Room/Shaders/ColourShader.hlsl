// Stores the world, view, and projection matrices.
// These are updated from C++ every frame.
cbuffer MatrixBuffer : register(b0)
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
};

// Data received by the vertex shader from the vertex buffer.
struct VertexInputType
{
    float3 position : POSITION;
    float4 colour : COLOR;
};

// Data sent from the vertex shader to the pixel shader.
struct PixelInputType
{
    float4 position : SV_POSITION;
    float4 colour : COLOR;
};

// Vertex shader.
// Converts each vertex from local model space into final screen space.
PixelInputType VSMain(VertexInputType input)
{
    PixelInputType output;

    // Convert the 3D position into a 4D vector for matrix multiplication.
    output.position = float4(input.position, 1.0f);

    // Apply world, view, and projection transformations.
    output.position = mul(output.position, worldMatrix);
    output.position = mul(output.position, viewMatrix);
    output.position = mul(output.position, projectionMatrix);

    // Pass the vertex colour through to the pixel shader.
    output.colour = input.colour;

    return output;
}

// Pixel shader.
// Outputs the interpolated colour for each pixel.
float4 PSMain(PixelInputType input) : SV_TARGET
{
    return input.colour;
}
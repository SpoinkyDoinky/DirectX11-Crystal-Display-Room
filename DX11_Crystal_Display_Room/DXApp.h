#pragma once

#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <string>

#include "Camera.h"

// DirectXMath is used for matrices, vectors, and 3D transformations.
using namespace DirectX;

class DXApp
{
public:
    DXApp();
    ~DXApp();

    bool Initialise(HINSTANCE hInstance, int nCmdShow);
    void Run();
    void Shutdown();

private:
    bool InitialiseWindow(HINSTANCE hInstance, int nCmdShow);
    bool InitialiseDirect3D();

    // Creates the first 3D scene objects.
    bool InitialiseScene();

    // Releases scene-specific resources such as buffers, shaders, textures, and camera.
    void ShutdownScene();

    // Renders one frame.
    void RenderFrame();

    // Renders the full scene.
    void RenderScene();

    // Helper function for drawing simple cube-based scene objects.
    // This keeps RenderScene cleaner and avoids repeating scale/rotation/translation code.
    void RenderSceneObject(
        const XMFLOAT3& scale,
        const XMFLOAT3& position,
        const XMFLOAT3& rotationRadians,
        ID3D11ShaderResourceView* textureView,
        bool isCrystalObject
    );

    // Renders the cube mesh using a supplied world matrix and texture.
    // isCrystalObject tells the shader whether the pulse effect should apply.
    void RenderCube(
        const XMMATRIX& worldMatrix,
        ID3D11ShaderResourceView* textureView,
        bool isCrystalObject
    );

    // Creates a small procedural checker texture in memory.
    bool CreateProceduralTexture(
        ID3D11ShaderResourceView** textureView,
        unsigned int colourA,
        unsigned int colourB
    );

    // Packs RGBA colour channels into the format used by the texture.
    unsigned int MakeTextureColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a);

    // Updates the window title so the current interaction states are visible.
    void UpdateWindowTitle();

    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

private:
    // Vertex structure for the textured, coloured, and lit cube.
    // Each vertex has position, colour, normal, and texture coordinates.
    struct VertexType
    {
        XMFLOAT3 position;
        XMFLOAT4 colour;
        XMFLOAT3 normal;
        XMFLOAT2 tex;
    };

    // Constant buffer structure sent to the vertex shader.
    struct MatrixBufferType
    {
        XMMATRIX worldMatrix;
        XMMATRIX viewMatrix;
        XMMATRIX projectionMatrix;
    };

    // Constant buffer structure sent to the pixel shader for lighting.
    struct LightBufferType
    {
        XMFLOAT4 diffuseColour;
        XMFLOAT3 lightDirection;

        // Padding keeps the structure aligned correctly for DirectX constant buffers.
        float padding;
    };

    // Constant buffer structure sent to the pixel shader for the crystal pulse effect.
    // DirectX constant buffers should be aligned to 16-byte boundaries.
    struct EffectBufferType
    {
        float time;
        float pulseEnabled;
        float isCrystalObject;
        float padding;
    };

private:
    HINSTANCE m_hInstance;
    HWND m_hwnd;

    int m_screenWidth;
    int m_screenHeight;

    // Core DirectX objects.
    ID3D11Device* m_device;
    ID3D11DeviceContext* m_deviceContext;
    IDXGISwapChain* m_swapChain;
    ID3D11RenderTargetView* m_renderTargetView;

    // Depth buffer objects.
    ID3D11Texture2D* m_depthStencilBuffer;
    ID3D11DepthStencilState* m_depthStencilState;
    ID3D11DepthStencilView* m_depthStencilView;

    // Cube mesh resources.
    ID3D11Buffer* m_vertexBuffer;
    ID3D11Buffer* m_indexBuffer;
    int m_indexCount;

    // Shader resources.
    ID3D11VertexShader* m_vertexShader;
    ID3D11PixelShader* m_pixelShader;
    ID3D11InputLayout* m_inputLayout;
    ID3D11Buffer* m_matrixBuffer;
    ID3D11Buffer* m_lightBuffer;
    ID3D11Buffer* m_effectBuffer;

    // Texture resources.
    ID3D11ShaderResourceView* m_floorTexture;
    ID3D11ShaderResourceView* m_wallTexture;
    ID3D11ShaderResourceView* m_crystalTexture;
    ID3D11SamplerState* m_samplerState;

    // Camera object used to move around the 3D scene.
    Camera* m_camera;

    // Projection matrix.
    XMMATRIX m_projectionMatrix;

    // Used to rotate the centre cube each frame.
    float m_rotation;

    // Shader effect state.
    float m_effectTime;
    bool m_pulseEffectEnabled;
    bool m_spaceWasDown;

    // Interaction states.
    bool m_rotationEnabled;
    bool m_rWasDown;

    bool m_strongLightingEnabled;
    bool m_lWasDown;
};
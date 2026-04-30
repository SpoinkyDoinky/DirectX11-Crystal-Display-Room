#include "DXApp.h"

// Constructor.
// Sets all variables to safe default values before the application starts.
DXApp::DXApp()
{
    m_hInstance = nullptr;
    m_hwnd = nullptr;

    // Window resolution.
    m_screenWidth = 1280;
    m_screenHeight = 720;

    // DirectX device objects.
    m_device = nullptr;
    m_deviceContext = nullptr;
    m_swapChain = nullptr;
    m_renderTargetView = nullptr;

    // Depth buffer objects.
    m_depthStencilBuffer = nullptr;
    m_depthStencilState = nullptr;
    m_depthStencilView = nullptr;

    // Cube mesh resources.
    m_vertexBuffer = nullptr;
    m_indexBuffer = nullptr;
    m_indexCount = 0;

    // Shader resources.
    m_vertexShader = nullptr;
    m_pixelShader = nullptr;
    m_inputLayout = nullptr;
    m_matrixBuffer = nullptr;
    m_lightBuffer = nullptr;
    m_effectBuffer = nullptr;

    // Texture resources.
    m_floorTexture = nullptr;
    m_wallTexture = nullptr;
    m_crystalTexture = nullptr;
    m_samplerState = nullptr;

    // Scene state.
    m_camera = nullptr;
    m_projectionMatrix = XMMatrixIdentity();
    m_rotation = 0.0f;

    // Shader effect state.
    m_effectTime = 0.0f;

    // Start enabled so the shader effect is immediately visible when the program runs.
    m_pulseEffectEnabled = true;

    // Used so Space toggles once per press instead of every frame it is held.
    m_spaceWasDown = false;

    // Rotation starts enabled so the central crystal is animated by default.
    m_rotationEnabled = true;
    m_rWasDown = false;

    // Strong lighting starts disabled so L visibly changes the scene.
    m_strongLightingEnabled = false;
    m_lWasDown = false;
}

// Destructor.
// Cleanup is handled manually in Shutdown().
DXApp::~DXApp()
{
}

// Main setup function.
// This first creates the application window, starts DirectX, then creates the scene.
bool DXApp::Initialise(HINSTANCE hInstance, int nCmdShow)
{
    if (!InitialiseWindow(hInstance, nCmdShow))
    {
        MessageBox(nullptr, L"Failed to initialise the window.", L"Error", MB_OK);
        return false;
    }

    if (!InitialiseDirect3D())
    {
        MessageBox(nullptr, L"Failed to initialise Direct3D.", L"Error", MB_OK);
        return false;
    }

    if (!InitialiseScene())
    {
        MessageBox(nullptr, L"Failed to initialise the 3D scene.", L"Error", MB_OK);
        return false;
    }

    // Shows the initial interaction states in the title bar.
    UpdateWindowTitle();

    return true;
}

// Creates the Win32 application window.
bool DXApp::InitialiseWindow(HINSTANCE hInstance, int nCmdShow)
{
    m_hInstance = hInstance;

    // Define the window class.
    WNDCLASSEX wc = {};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = DXApp::WindowProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = L"DX11CrystalDisplayRoomWindowClass";

    // Register the window class with Windows.
    if (!RegisterClassEx(&wc))
    {
        return false;
    }

    // Adjust the outer window size so the internal client area is exactly 1280x720.
    RECT windowRect = { 0, 0, m_screenWidth, m_screenHeight };
    AdjustWindowRect(&windowRect, WS_OVERLAPPEDWINDOW, FALSE);

    // Create the actual application window.
    m_hwnd = CreateWindowEx(
        0,
        L"DX11CrystalDisplayRoomWindowClass",
        L"DirectX 11 Crystal Display Room",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        windowRect.right - windowRect.left,
        windowRect.bottom - windowRect.top,
        nullptr,
        nullptr,
        hInstance,
        nullptr
    );

    if (!m_hwnd)
    {
        return false;
    }

    // Show the window on screen.
    ShowWindow(m_hwnd, nCmdShow);
    UpdateWindow(m_hwnd);

    // Hide the cursor while the DirectX window is active.
    ShowCursor(FALSE);

    return true;
}

// Starts DirectX 11.
// This creates the device, swap chain, render target, depth buffer, and viewport.
bool DXApp::InitialiseDirect3D()
{
    // The swap chain controls how rendered frames are presented to the window.
    DXGI_SWAP_CHAIN_DESC swapChainDesc = {};
    swapChainDesc.BufferCount = 1;
    swapChainDesc.BufferDesc.Width = m_screenWidth;
    swapChainDesc.BufferDesc.Height = m_screenHeight;
    swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    swapChainDesc.BufferDesc.RefreshRate.Numerator = 60;
    swapChainDesc.BufferDesc.RefreshRate.Denominator = 1;
    swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    swapChainDesc.OutputWindow = m_hwnd;
    swapChainDesc.SampleDesc.Count = 1;
    swapChainDesc.SampleDesc.Quality = 0;
    swapChainDesc.Windowed = TRUE;

    // We are targeting DirectX 11.
    D3D_FEATURE_LEVEL featureLevel;
    D3D_FEATURE_LEVEL featureLevels[] =
    {
        D3D_FEATURE_LEVEL_11_0
    };

    // Create the DirectX device, device context, and swap chain.
    HRESULT result = D3D11CreateDeviceAndSwapChain(
        nullptr,
        D3D_DRIVER_TYPE_HARDWARE,
        nullptr,
        0,
        featureLevels,
        1,
        D3D11_SDK_VERSION,
        &swapChainDesc,
        &m_swapChain,
        &m_device,
        &featureLevel,
        &m_deviceContext
    );

    if (FAILED(result))
    {
        return false;
    }

    // Get the back buffer from the swap chain.
    ID3D11Texture2D* backBuffer = nullptr;

    result = m_swapChain->GetBuffer(
        0,
        __uuidof(ID3D11Texture2D),
        reinterpret_cast<void**>(&backBuffer)
    );

    if (FAILED(result))
    {
        return false;
    }

    // Create a render target view so DirectX can render into the back buffer.
    result = m_device->CreateRenderTargetView(
        backBuffer,
        nullptr,
        &m_renderTargetView
    );

    // Release the temporary back buffer pointer.
    backBuffer->Release();
    backBuffer = nullptr;

    if (FAILED(result))
    {
        return false;
    }

    // Create the depth buffer.
    D3D11_TEXTURE2D_DESC depthBufferDesc = {};
    depthBufferDesc.Width = m_screenWidth;
    depthBufferDesc.Height = m_screenHeight;
    depthBufferDesc.MipLevels = 1;
    depthBufferDesc.ArraySize = 1;
    depthBufferDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    depthBufferDesc.SampleDesc.Count = 1;
    depthBufferDesc.SampleDesc.Quality = 0;
    depthBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    depthBufferDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;

    result = m_device->CreateTexture2D(
        &depthBufferDesc,
        nullptr,
        &m_depthStencilBuffer
    );

    if (FAILED(result))
    {
        return false;
    }

    // Create the depth stencil state.
    D3D11_DEPTH_STENCIL_DESC depthStencilDesc = {};
    depthStencilDesc.DepthEnable = true;
    depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    depthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS;

    depthStencilDesc.StencilEnable = true;
    depthStencilDesc.StencilReadMask = 0xFF;
    depthStencilDesc.StencilWriteMask = 0xFF;

    depthStencilDesc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    depthStencilDesc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_INCR;
    depthStencilDesc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    depthStencilDesc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;

    depthStencilDesc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    depthStencilDesc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_DECR;
    depthStencilDesc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    depthStencilDesc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;

    result = m_device->CreateDepthStencilState(
        &depthStencilDesc,
        &m_depthStencilState
    );

    if (FAILED(result))
    {
        return false;
    }

    // Apply the depth stencil state.
    m_deviceContext->OMSetDepthStencilState(m_depthStencilState, 1);

    // Create the depth stencil view.
    D3D11_DEPTH_STENCIL_VIEW_DESC depthStencilViewDesc = {};
    depthStencilViewDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    depthStencilViewDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
    depthStencilViewDesc.Texture2D.MipSlice = 0;

    result = m_device->CreateDepthStencilView(
        m_depthStencilBuffer,
        &depthStencilViewDesc,
        &m_depthStencilView
    );

    if (FAILED(result))
    {
        return false;
    }

    // Set both the render target and depth buffer.
    m_deviceContext->OMSetRenderTargets(
        1,
        &m_renderTargetView,
        m_depthStencilView
    );

    // Set the viewport area.
    D3D11_VIEWPORT viewport = {};
    viewport.Width = static_cast<float>(m_screenWidth);
    viewport.Height = static_cast<float>(m_screenHeight);
    viewport.MinDepth = 0.0f;
    viewport.MaxDepth = 1.0f;
    viewport.TopLeftX = 0.0f;
    viewport.TopLeftY = 0.0f;

    m_deviceContext->RSSetViewports(1, &viewport);

    return true;
}

// Creates the cube mesh, shaders, input layout, constant buffers, textures, and camera.
bool DXApp::InitialiseScene()
{
    // The cube uses 24 vertices because each face needs its own normal and texture coordinates.
    // Vertex colours are intentionally not pure white; they act as a material tint.
    VertexType vertices[] =
    {
        // Back face - soft red tint.
        { XMFLOAT3(-1.0f, -1.0f, -1.0f), XMFLOAT4(0.75f, 0.35f, 0.35f, 1.0f), XMFLOAT3(0.0f, 0.0f, -1.0f), XMFLOAT2(0.0f, 1.0f) },
        { XMFLOAT3(-1.0f,  1.0f, -1.0f), XMFLOAT4(0.75f, 0.35f, 0.35f, 1.0f), XMFLOAT3(0.0f, 0.0f, -1.0f), XMFLOAT2(0.0f, 0.0f) },
        { XMFLOAT3(1.0f,  1.0f, -1.0f), XMFLOAT4(0.75f, 0.35f, 0.35f, 1.0f), XMFLOAT3(0.0f, 0.0f, -1.0f), XMFLOAT2(1.0f, 0.0f) },
        { XMFLOAT3(1.0f, -1.0f, -1.0f), XMFLOAT4(0.75f, 0.35f, 0.35f, 1.0f), XMFLOAT3(0.0f, 0.0f, -1.0f), XMFLOAT2(1.0f, 1.0f) },

        // Front face - cyan tint.
        { XMFLOAT3(-1.0f, -1.0f,  1.0f), XMFLOAT4(0.45f, 0.85f, 1.0f, 1.0f), XMFLOAT3(0.0f, 0.0f, 1.0f), XMFLOAT2(0.0f, 1.0f) },
        { XMFLOAT3(1.0f, -1.0f,  1.0f), XMFLOAT4(0.45f, 0.85f, 1.0f, 1.0f), XMFLOAT3(0.0f, 0.0f, 1.0f), XMFLOAT2(1.0f, 1.0f) },
        { XMFLOAT3(1.0f,  1.0f,  1.0f), XMFLOAT4(0.45f, 0.85f, 1.0f, 1.0f), XMFLOAT3(0.0f, 0.0f, 1.0f), XMFLOAT2(1.0f, 0.0f) },
        { XMFLOAT3(-1.0f,  1.0f,  1.0f), XMFLOAT4(0.45f, 0.85f, 1.0f, 1.0f), XMFLOAT3(0.0f, 0.0f, 1.0f), XMFLOAT2(0.0f, 0.0f) },

        // Left face - green tint.
        { XMFLOAT3(-1.0f, -1.0f,  1.0f), XMFLOAT4(0.45f, 0.85f, 0.45f, 1.0f), XMFLOAT3(-1.0f, 0.0f, 0.0f), XMFLOAT2(0.0f, 1.0f) },
        { XMFLOAT3(-1.0f,  1.0f,  1.0f), XMFLOAT4(0.45f, 0.85f, 0.45f, 1.0f), XMFLOAT3(-1.0f, 0.0f, 0.0f), XMFLOAT2(0.0f, 0.0f) },
        { XMFLOAT3(-1.0f,  1.0f, -1.0f), XMFLOAT4(0.45f, 0.85f, 0.45f, 1.0f), XMFLOAT3(-1.0f, 0.0f, 0.0f), XMFLOAT2(1.0f, 0.0f) },
        { XMFLOAT3(-1.0f, -1.0f, -1.0f), XMFLOAT4(0.45f, 0.85f, 0.45f, 1.0f), XMFLOAT3(-1.0f, 0.0f, 0.0f), XMFLOAT2(1.0f, 1.0f) },

        // Right face - yellow tint.
        { XMFLOAT3(1.0f, -1.0f, -1.0f), XMFLOAT4(0.95f, 0.8f, 0.35f, 1.0f), XMFLOAT3(1.0f, 0.0f, 0.0f), XMFLOAT2(0.0f, 1.0f) },
        { XMFLOAT3(1.0f,  1.0f, -1.0f), XMFLOAT4(0.95f, 0.8f, 0.35f, 1.0f), XMFLOAT3(1.0f, 0.0f, 0.0f), XMFLOAT2(0.0f, 0.0f) },
        { XMFLOAT3(1.0f,  1.0f,  1.0f), XMFLOAT4(0.95f, 0.8f, 0.35f, 1.0f), XMFLOAT3(1.0f, 0.0f, 0.0f), XMFLOAT2(1.0f, 0.0f) },
        { XMFLOAT3(1.0f, -1.0f,  1.0f), XMFLOAT4(0.95f, 0.8f, 0.35f, 1.0f), XMFLOAT3(1.0f, 0.0f, 0.0f), XMFLOAT2(1.0f, 1.0f) },

        // Top face - purple tint.
        { XMFLOAT3(-1.0f, 1.0f, -1.0f), XMFLOAT4(0.75f, 0.5f, 0.95f, 1.0f), XMFLOAT3(0.0f, 1.0f, 0.0f), XMFLOAT2(0.0f, 1.0f) },
        { XMFLOAT3(-1.0f, 1.0f,  1.0f), XMFLOAT4(0.75f, 0.5f, 0.95f, 1.0f), XMFLOAT3(0.0f, 1.0f, 0.0f), XMFLOAT2(0.0f, 0.0f) },
        { XMFLOAT3(1.0f, 1.0f,  1.0f), XMFLOAT4(0.75f, 0.5f, 0.95f, 1.0f), XMFLOAT3(0.0f, 1.0f, 0.0f), XMFLOAT2(1.0f, 0.0f) },
        { XMFLOAT3(1.0f, 1.0f, -1.0f), XMFLOAT4(0.75f, 0.5f, 0.95f, 1.0f), XMFLOAT3(0.0f, 1.0f, 0.0f), XMFLOAT2(1.0f, 1.0f) },

        // Bottom face - grey tint.
        { XMFLOAT3(-1.0f, -1.0f,  1.0f), XMFLOAT4(0.45f, 0.45f, 0.45f, 1.0f), XMFLOAT3(0.0f, -1.0f, 0.0f), XMFLOAT2(0.0f, 1.0f) },
        { XMFLOAT3(-1.0f, -1.0f, -1.0f), XMFLOAT4(0.45f, 0.45f, 0.45f, 1.0f), XMFLOAT3(0.0f, -1.0f, 0.0f), XMFLOAT2(0.0f, 0.0f) },
        { XMFLOAT3(1.0f, -1.0f, -1.0f), XMFLOAT4(0.45f, 0.45f, 0.45f, 1.0f), XMFLOAT3(0.0f, -1.0f, 0.0f), XMFLOAT2(1.0f, 0.0f) },
        { XMFLOAT3(1.0f, -1.0f,  1.0f), XMFLOAT4(0.45f, 0.45f, 0.45f, 1.0f), XMFLOAT3(0.0f, -1.0f, 0.0f), XMFLOAT2(1.0f, 1.0f) }
    };

    // Indices define the cube triangles.
    unsigned long indices[] =
    {
        0, 1, 2,
        0, 2, 3,

        4, 5, 6,
        4, 6, 7,

        8, 9, 10,
        8, 10, 11,

        12, 13, 14,
        12, 14, 15,

        16, 17, 18,
        16, 18, 19,

        20, 21, 22,
        20, 22, 23
    };

    m_indexCount = 36;

    // Create the vertex buffer.
    D3D11_BUFFER_DESC vertexBufferDesc = {};
    vertexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    vertexBufferDesc.ByteWidth = sizeof(VertexType) * 24;
    vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

    D3D11_SUBRESOURCE_DATA vertexData = {};
    vertexData.pSysMem = vertices;

    HRESULT result = m_device->CreateBuffer(
        &vertexBufferDesc,
        &vertexData,
        &m_vertexBuffer
    );

    if (FAILED(result))
    {
        MessageBox(nullptr, L"Failed to create the cube vertex buffer.", L"Scene Error", MB_OK);
        return false;
    }

    // Create the index buffer.
    D3D11_BUFFER_DESC indexBufferDesc = {};
    indexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    indexBufferDesc.ByteWidth = sizeof(unsigned long) * m_indexCount;
    indexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;

    D3D11_SUBRESOURCE_DATA indexData = {};
    indexData.pSysMem = indices;

    result = m_device->CreateBuffer(
        &indexBufferDesc,
        &indexData,
        &m_indexBuffer
    );

    if (FAILED(result))
    {
        MessageBox(nullptr, L"Failed to create the cube index buffer.", L"Scene Error", MB_OK);
        return false;
    }

    // Shader buffers hold the compiled shader code before the final shader objects are created.
    ID3DBlob* vertexShaderBuffer = nullptr;
    ID3DBlob* pixelShaderBuffer = nullptr;
    ID3DBlob* errorMessage = nullptr;

    // Compile the vertex shader from the HLSL file.
    result = D3DCompileFromFile(
        L"Shaders/ColourShader.hlsl",
        nullptr,
        nullptr,
        "VSMain",
        "vs_5_0",
        D3D10_SHADER_ENABLE_STRICTNESS,
        0,
        &vertexShaderBuffer,
        &errorMessage
    );

    if (FAILED(result))
    {
        if (errorMessage)
        {
            MessageBoxA(nullptr, static_cast<char*>(errorMessage->GetBufferPointer()), "Vertex Shader Compile Error", MB_OK);
            errorMessage->Release();
            errorMessage = nullptr;
        }
        else
        {
            MessageBox(nullptr, L"Could not find or open Shaders/ColourShader.hlsl.", L"Vertex Shader File Error", MB_OK);
        }

        return false;
    }

    // Compile the pixel shader from the same HLSL file.
    result = D3DCompileFromFile(
        L"Shaders/ColourShader.hlsl",
        nullptr,
        nullptr,
        "PSMain",
        "ps_5_0",
        D3D10_SHADER_ENABLE_STRICTNESS,
        0,
        &pixelShaderBuffer,
        &errorMessage
    );

    if (FAILED(result))
    {
        if (errorMessage)
        {
            MessageBoxA(nullptr, static_cast<char*>(errorMessage->GetBufferPointer()), "Pixel Shader Compile Error", MB_OK);
            errorMessage->Release();
            errorMessage = nullptr;
        }
        else
        {
            MessageBox(nullptr, L"Could not find or open Shaders/ColourShader.hlsl while compiling the pixel shader.", L"Pixel Shader File Error", MB_OK);
        }

        if (vertexShaderBuffer)
        {
            vertexShaderBuffer->Release();
            vertexShaderBuffer = nullptr;
        }

        return false;
    }

    // Create the vertex shader object.
    result = m_device->CreateVertexShader(
        vertexShaderBuffer->GetBufferPointer(),
        vertexShaderBuffer->GetBufferSize(),
        nullptr,
        &m_vertexShader
    );

    if (FAILED(result))
    {
        MessageBox(nullptr, L"Failed to create the vertex shader.", L"Scene Error", MB_OK);
        vertexShaderBuffer->Release();
        pixelShaderBuffer->Release();
        return false;
    }

    // Create the pixel shader object.
    result = m_device->CreatePixelShader(
        pixelShaderBuffer->GetBufferPointer(),
        pixelShaderBuffer->GetBufferSize(),
        nullptr,
        &m_pixelShader
    );

    if (FAILED(result))
    {
        MessageBox(nullptr, L"Failed to create the pixel shader.", L"Scene Error", MB_OK);
        vertexShaderBuffer->Release();
        pixelShaderBuffer->Release();
        return false;
    }

    // Describe the vertex layout.
    D3D11_INPUT_ELEMENT_DESC polygonLayout[4];

    polygonLayout[0].SemanticName = "POSITION";
    polygonLayout[0].SemanticIndex = 0;
    polygonLayout[0].Format = DXGI_FORMAT_R32G32B32_FLOAT;
    polygonLayout[0].InputSlot = 0;
    polygonLayout[0].AlignedByteOffset = 0;
    polygonLayout[0].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
    polygonLayout[0].InstanceDataStepRate = 0;

    // HLSL requires the semantic name COLOR.
    polygonLayout[1].SemanticName = "COLOR";
    polygonLayout[1].SemanticIndex = 0;
    polygonLayout[1].Format = DXGI_FORMAT_R32G32B32A32_FLOAT;
    polygonLayout[1].InputSlot = 0;
    polygonLayout[1].AlignedByteOffset = D3D11_APPEND_ALIGNED_ELEMENT;
    polygonLayout[1].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
    polygonLayout[1].InstanceDataStepRate = 0;

    polygonLayout[2].SemanticName = "NORMAL";
    polygonLayout[2].SemanticIndex = 0;
    polygonLayout[2].Format = DXGI_FORMAT_R32G32B32_FLOAT;
    polygonLayout[2].InputSlot = 0;
    polygonLayout[2].AlignedByteOffset = D3D11_APPEND_ALIGNED_ELEMENT;
    polygonLayout[2].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
    polygonLayout[2].InstanceDataStepRate = 0;

    polygonLayout[3].SemanticName = "TEXCOORD";
    polygonLayout[3].SemanticIndex = 0;
    polygonLayout[3].Format = DXGI_FORMAT_R32G32_FLOAT;
    polygonLayout[3].InputSlot = 0;
    polygonLayout[3].AlignedByteOffset = D3D11_APPEND_ALIGNED_ELEMENT;
    polygonLayout[3].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
    polygonLayout[3].InstanceDataStepRate = 0;

    unsigned int numElements = sizeof(polygonLayout) / sizeof(polygonLayout[0]);

    // Create the input layout.
    result = m_device->CreateInputLayout(
        polygonLayout,
        numElements,
        vertexShaderBuffer->GetBufferPointer(),
        vertexShaderBuffer->GetBufferSize(),
        &m_inputLayout
    );

    vertexShaderBuffer->Release();
    vertexShaderBuffer = nullptr;

    pixelShaderBuffer->Release();
    pixelShaderBuffer = nullptr;

    if (FAILED(result))
    {
        MessageBox(nullptr, L"Failed to create the input layout.", L"Scene Error", MB_OK);
        return false;
    }

    // Create the matrix constant buffer.
    D3D11_BUFFER_DESC matrixBufferDesc = {};
    matrixBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    matrixBufferDesc.ByteWidth = sizeof(MatrixBufferType);
    matrixBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    matrixBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    result = m_device->CreateBuffer(
        &matrixBufferDesc,
        nullptr,
        &m_matrixBuffer
    );

    if (FAILED(result))
    {
        MessageBox(nullptr, L"Failed to create the matrix constant buffer.", L"Scene Error", MB_OK);
        return false;
    }

    // Create the light constant buffer.
    D3D11_BUFFER_DESC lightBufferDesc = {};
    lightBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    lightBufferDesc.ByteWidth = sizeof(LightBufferType);
    lightBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    lightBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    result = m_device->CreateBuffer(
        &lightBufferDesc,
        nullptr,
        &m_lightBuffer
    );

    if (FAILED(result))
    {
        MessageBox(nullptr, L"Failed to create the light constant buffer.", L"Scene Error", MB_OK);
        return false;
    }

    // Create the effect constant buffer.
    D3D11_BUFFER_DESC effectBufferDesc = {};
    effectBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    effectBufferDesc.ByteWidth = sizeof(EffectBufferType);
    effectBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    effectBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    result = m_device->CreateBuffer(
        &effectBufferDesc,
        nullptr,
        &m_effectBuffer
    );

    if (FAILED(result))
    {
        MessageBox(nullptr, L"Failed to create the effect constant buffer.", L"Scene Error", MB_OK);
        return false;
    }

    // Create procedural textures.
    if (!CreateProceduralTexture(
        &m_floorTexture,
        MakeTextureColour(70, 70, 75, 255),
        MakeTextureColour(120, 120, 125, 255)))
    {
        MessageBox(nullptr, L"Failed to create the floor texture.", L"Texture Error", MB_OK);
        return false;
    }

    if (!CreateProceduralTexture(
        &m_wallTexture,
        MakeTextureColour(20, 30, 50, 255),
        MakeTextureColour(45, 65, 100, 255)))
    {
        MessageBox(nullptr, L"Failed to create the wall texture.", L"Texture Error", MB_OK);
        return false;
    }

    if (!CreateProceduralTexture(
        &m_crystalTexture,
        MakeTextureColour(35, 160, 255, 255),
        MakeTextureColour(160, 230, 255, 255)))
    {
        MessageBox(nullptr, L"Failed to create the crystal texture.", L"Texture Error", MB_OK);
        return false;
    }

    // Create a sampler state.
    D3D11_SAMPLER_DESC samplerDesc = {};
    samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.MipLODBias = 0.0f;
    samplerDesc.MaxAnisotropy = 1;
    samplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
    samplerDesc.BorderColor[0] = 0.0f;
    samplerDesc.BorderColor[1] = 0.0f;
    samplerDesc.BorderColor[2] = 0.0f;
    samplerDesc.BorderColor[3] = 0.0f;
    samplerDesc.MinLOD = 0;
    samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;

    result = m_device->CreateSamplerState(&samplerDesc, &m_samplerState);

    if (FAILED(result))
    {
        MessageBox(nullptr, L"Failed to create the texture sampler state.", L"Texture Error", MB_OK);
        return false;
    }

    // Create the camera.
    m_camera = new Camera();

    if (!m_camera)
    {
        MessageBox(nullptr, L"Failed to create the camera.", L"Scene Error", MB_OK);
        return false;
    }

    m_camera->SetPosition(0.0f, 0.0f, -6.0f);
    m_camera->SetRotation(0.0f, 0.0f, 0.0f);
    m_camera->Render();

    // Create the projection matrix.
    float aspectRatio = static_cast<float>(m_screenWidth) / static_cast<float>(m_screenHeight);
    m_projectionMatrix = XMMatrixPerspectiveFovLH(XM_PIDIV4, aspectRatio, 0.1f, 100.0f);

    return true;
}

// Main application loop.
void DXApp::Run()
{
    MSG msg = {};

    while (msg.message != WM_QUIT)
    {
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        else
        {
            RenderFrame();
        }
    }
}

// Renders one frame.
void DXApp::RenderFrame()
{
    // Dark blue/grey background colour.
    float clearColour[4] = { 0.05f, 0.08f, 0.12f, 1.0f };

    m_deviceContext->ClearRenderTargetView(m_renderTargetView, clearColour);

    m_deviceContext->ClearDepthStencilView(
        m_depthStencilView,
        D3D11_CLEAR_DEPTH,
        1.0f,
        0
    );

    // Update the camera using WASD and mouse movement.
    if (m_camera)
    {
        m_camera->Update(0.05f, m_hwnd);
        m_camera->Render();
    }

    // Space toggles the shader-driven crystal pulse effect.
    bool spaceDown = (GetAsyncKeyState(VK_SPACE) & 0x8000) != 0;

    if (spaceDown && !m_spaceWasDown)
    {
        m_pulseEffectEnabled = !m_pulseEffectEnabled;
        UpdateWindowTitle();
    }

    m_spaceWasDown = spaceDown;

    // R toggles rotation for the centre crystal and rear display cube.
    bool rDown = (GetAsyncKeyState('R') & 0x8000) != 0;

    if (rDown && !m_rWasDown)
    {
        m_rotationEnabled = !m_rotationEnabled;
        UpdateWindowTitle();
    }

    m_rWasDown = rDown;

    // L toggles lighting intensity.
    bool lDown = (GetAsyncKeyState('L') & 0x8000) != 0;

    if (lDown && !m_lWasDown)
    {
        m_strongLightingEnabled = !m_strongLightingEnabled;
        UpdateWindowTitle();
    }

    m_lWasDown = lDown;

    // Rotate the centre cube only when rotation is enabled.
    if (m_rotationEnabled)
    {
        m_rotation += 0.01f;

        if (m_rotation > XM_2PI)
        {
            m_rotation -= XM_2PI;
        }
    }

    // Increase the effect timer every frame.
    // This timer drives the pulsing shader effect.
    m_effectTime += 0.016f;

    if (m_effectTime > 1000.0f)
    {
        m_effectTime = 0.0f;
    }

    RenderScene();

    m_swapChain->Present(1, 0);
}

// Packs red, green, blue, and alpha values into one 32-bit texture colour.
unsigned int DXApp::MakeTextureColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    return static_cast<unsigned int>(r) |
        (static_cast<unsigned int>(g) << 8) |
        (static_cast<unsigned int>(b) << 16) |
        (static_cast<unsigned int>(a) << 24);
}

// Creates a simple checker texture entirely in code.
bool DXApp::CreateProceduralTexture(
    ID3D11ShaderResourceView** textureView,
    unsigned int colourA,
    unsigned int colourB)
{
    const int textureWidth = 64;
    const int textureHeight = 64;
    const int checkerSize = 8;

    unsigned int textureData[textureWidth * textureHeight];

    // Fill the texture with a checker pattern.
    for (int y = 0; y < textureHeight; y++)
    {
        for (int x = 0; x < textureWidth; x++)
        {
            bool useFirstColour = ((x / checkerSize) + (y / checkerSize)) % 2 == 0;
            textureData[(y * textureWidth) + x] = useFirstColour ? colourA : colourB;
        }
    }

    // Describe the texture resource.
    D3D11_TEXTURE2D_DESC textureDesc = {};
    textureDesc.Width = textureWidth;
    textureDesc.Height = textureHeight;
    textureDesc.MipLevels = 1;
    textureDesc.ArraySize = 1;
    textureDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    textureDesc.SampleDesc.Count = 1;
    textureDesc.SampleDesc.Quality = 0;
    textureDesc.Usage = D3D11_USAGE_DEFAULT;
    textureDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

    D3D11_SUBRESOURCE_DATA initData = {};
    initData.pSysMem = textureData;
    initData.SysMemPitch = textureWidth * sizeof(unsigned int);

    ID3D11Texture2D* texture = nullptr;

    HRESULT result = m_device->CreateTexture2D(
        &textureDesc,
        &initData,
        &texture
    );

    if (FAILED(result))
    {
        return false;
    }

    // Describe how the shader will view this texture.
    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
    srvDesc.Format = textureDesc.Format;
    srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    srvDesc.Texture2D.MostDetailedMip = 0;
    srvDesc.Texture2D.MipLevels = 1;

    result = m_device->CreateShaderResourceView(
        texture,
        &srvDesc,
        textureView
    );

    texture->Release();
    texture = nullptr;

    return !FAILED(result);
}

// Updates the title bar to show which interactive features are enabled.
void DXApp::UpdateWindowTitle()
{
    std::wstring title = L"DirectX 11 Crystal Display Room | ";

    title += m_pulseEffectEnabled ? L"Pulse ON | " : L"Pulse OFF | ";
    title += m_rotationEnabled ? L"Rotation ON | " : L"Rotation OFF | ";
    title += m_strongLightingEnabled ? L"Lighting HIGH" : L"Lighting NORMAL";

    SetWindowText(m_hwnd, title.c_str());
}

// Helper function for rendering a cube-based scene object.
// It builds the world matrix from scale, rotation, and position values.
void DXApp::RenderSceneObject(
    const XMFLOAT3& scale,
    const XMFLOAT3& position,
    const XMFLOAT3& rotationRadians,
    ID3D11ShaderResourceView* textureView,
    bool isCrystalObject)
{
    XMMATRIX worldMatrix =
        XMMatrixRotationRollPitchYaw(rotationRadians.x, rotationRadians.y, rotationRadians.z) *
        XMMatrixScaling(scale.x, scale.y, scale.z) *
        XMMatrixTranslation(position.x, position.y, position.z);

    RenderCube(worldMatrix, textureView, isCrystalObject);
}

// Renders the full 3D scene.
// The helper function keeps this scene description easier to read and edit.
void DXApp::RenderScene()
{
    const XMFLOAT3 noRotation = XMFLOAT3(0.0f, 0.0f, 0.0f);

    // Room structure.
    RenderSceneObject(
        XMFLOAT3(10.0f, 0.1f, 10.0f),
        XMFLOAT3(0.0f, -2.0f, 2.0f),
        noRotation,
        m_floorTexture,
        false
    );

    RenderSceneObject(
        XMFLOAT3(10.0f, 4.0f, 0.1f),
        XMFLOAT3(0.0f, 0.0f, 7.0f),
        noRotation,
        m_wallTexture,
        false
    );

    RenderSceneObject(
        XMFLOAT3(0.1f, 4.0f, 10.0f),
        XMFLOAT3(-5.0f, 0.0f, 2.0f),
        noRotation,
        m_wallTexture,
        false
    );

    RenderSceneObject(
        XMFLOAT3(0.1f, 4.0f, 10.0f),
        XMFLOAT3(5.0f, 0.0f, 2.0f),
        noRotation,
        m_wallTexture,
        false
    );

    // Central raised base.
    RenderSceneObject(
        XMFLOAT3(1.45f, 0.25f, 1.45f),
        XMFLOAT3(0.0f, -1.65f, 2.0f),
        noRotation,
        m_floorTexture,
        false
    );

    // Main rotating crystal.
    RenderSceneObject(
        XMFLOAT3(1.0f, 1.0f, 1.0f),
        XMFLOAT3(0.0f, 0.0f, 2.0f),
        XMFLOAT3(m_rotation * 0.5f, m_rotation, 0.0f),
        m_crystalTexture,
        true
    );

    // Left display plinth and crystal.
    RenderSceneObject(
        XMFLOAT3(0.95f, 0.45f, 0.95f),
        XMFLOAT3(-2.5f, -1.65f, 3.0f),
        noRotation,
        m_floorTexture,
        false
    );

    RenderSceneObject(
        XMFLOAT3(0.75f, 0.75f, 0.75f),
        XMFLOAT3(-2.5f, -0.75f, 3.0f),
        XMFLOAT3(0.0f, -0.4f, 0.0f),
        m_crystalTexture,
        true
    );

    // Right display plinth and crystal.
    RenderSceneObject(
        XMFLOAT3(0.95f, 0.45f, 0.95f),
        XMFLOAT3(2.5f, -1.65f, 3.0f),
        noRotation,
        m_floorTexture,
        false
    );

    RenderSceneObject(
        XMFLOAT3(0.75f, 0.75f, 0.75f),
        XMFLOAT3(2.5f, -0.75f, 3.0f),
        XMFLOAT3(0.0f, 0.4f, 0.0f),
        m_crystalTexture,
        true
    );

    // Rear display plinth and crystal.
    RenderSceneObject(
        XMFLOAT3(0.85f, 0.35f, 0.85f),
        XMFLOAT3(0.0f, -1.7f, 5.5f),
        noRotation,
        m_floorTexture,
        false
    );

    RenderSceneObject(
        XMFLOAT3(0.6f, 0.6f, 0.6f),
        XMFLOAT3(0.0f, -1.0f, 5.5f),
        XMFLOAT3(0.0f, m_rotation * 0.4f, 0.0f),
        m_crystalTexture,
        true
    );

    // Decorative panels and light-strip style objects.
    RenderSceneObject(
        XMFLOAT3(2.4f, 1.1f, 0.08f),
        XMFLOAT3(0.0f, 0.4f, 6.86f),
        noRotation,
        m_crystalTexture,
        true
    );

    RenderSceneObject(
        XMFLOAT3(3.5f, 0.08f, 0.35f),
        XMFLOAT3(0.0f, 1.9f, 2.0f),
        noRotation,
        m_crystalTexture,
        true
    );

    RenderSceneObject(
        XMFLOAT3(0.08f, 0.15f, 3.0f),
        XMFLOAT3(-4.85f, 1.1f, 2.0f),
        noRotation,
        m_crystalTexture,
        true
    );

    RenderSceneObject(
        XMFLOAT3(0.08f, 0.15f, 3.0f),
        XMFLOAT3(4.85f, 1.1f, 2.0f),
        noRotation,
        m_crystalTexture,
        true
    );
}

// Sends one cube object to the GPU, then draws it.
void DXApp::RenderCube(
    const XMMATRIX& worldMatrix,
    ID3D11ShaderResourceView* textureView,
    bool isCrystalObject)
{
    // Update matrix data.
    MatrixBufferType matrixData;
    matrixData.worldMatrix = XMMatrixTranspose(worldMatrix);
    matrixData.viewMatrix = XMMatrixTranspose(m_camera->GetViewMatrix());
    matrixData.projectionMatrix = XMMatrixTranspose(m_projectionMatrix);

    D3D11_MAPPED_SUBRESOURCE mappedResource = {};

    HRESULT result = m_deviceContext->Map(
        m_matrixBuffer,
        0,
        D3D11_MAP_WRITE_DISCARD,
        0,
        &mappedResource
    );

    if (FAILED(result))
    {
        return;
    }

    MatrixBufferType* dataPtr = static_cast<MatrixBufferType*>(mappedResource.pData);
    *dataPtr = matrixData;

    m_deviceContext->Unmap(m_matrixBuffer, 0);

    // Set the vertex buffer.
    unsigned int stride = sizeof(VertexType);
    unsigned int offset = 0;

    m_deviceContext->IASetVertexBuffers(
        0,
        1,
        &m_vertexBuffer,
        &stride,
        &offset
    );

    // Set the index buffer.
    m_deviceContext->IASetIndexBuffer(
        m_indexBuffer,
        DXGI_FORMAT_R32_UINT,
        0
    );

    m_deviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    m_deviceContext->IASetInputLayout(m_inputLayout);

    // Set the shaders.
    m_deviceContext->VSSetShader(m_vertexShader, nullptr, 0);
    m_deviceContext->PSSetShader(m_pixelShader, nullptr, 0);

    // Set the texture and sampler used by the pixel shader.
    m_deviceContext->PSSetShaderResources(0, 1, &textureView);
    m_deviceContext->PSSetSamplers(0, 1, &m_samplerState);

    // Send the matrix buffer to the vertex shader.
    m_deviceContext->VSSetConstantBuffers(0, 1, &m_matrixBuffer);

    // Prepare directional light data.
    // L toggles between normal and stronger lighting.
    LightBufferType lightData;

    if (m_strongLightingEnabled)
    {
        lightData.diffuseColour = XMFLOAT4(1.25f, 1.25f, 1.25f, 1.0f);
    }
    else
    {
        lightData.diffuseColour = XMFLOAT4(0.9f, 0.9f, 0.9f, 1.0f);
    }

    lightData.lightDirection = XMFLOAT3(0.5f, -1.0f, 0.5f);
    lightData.padding = 0.0f;

    D3D11_MAPPED_SUBRESOURCE mappedLightResource = {};

    result = m_deviceContext->Map(
        m_lightBuffer,
        0,
        D3D11_MAP_WRITE_DISCARD,
        0,
        &mappedLightResource
    );

    if (FAILED(result))
    {
        return;
    }

    LightBufferType* lightDataPtr = static_cast<LightBufferType*>(mappedLightResource.pData);
    *lightDataPtr = lightData;

    m_deviceContext->Unmap(m_lightBuffer, 0);

    // Send the light buffer to the pixel shader.
    m_deviceContext->PSSetConstantBuffers(1, 1, &m_lightBuffer);

    // Prepare shader effect data.
    // Only crystal objects receive the pulsing effect.
    EffectBufferType effectData;
    effectData.time = m_effectTime;
    effectData.pulseEnabled = m_pulseEffectEnabled ? 1.0f : 0.0f;
    effectData.isCrystalObject = isCrystalObject ? 1.0f : 0.0f;
    effectData.padding = 0.0f;

    D3D11_MAPPED_SUBRESOURCE mappedEffectResource = {};

    result = m_deviceContext->Map(
        m_effectBuffer,
        0,
        D3D11_MAP_WRITE_DISCARD,
        0,
        &mappedEffectResource
    );

    if (FAILED(result))
    {
        return;
    }

    EffectBufferType* effectDataPtr = static_cast<EffectBufferType*>(mappedEffectResource.pData);
    *effectDataPtr = effectData;

    m_deviceContext->Unmap(m_effectBuffer, 0);

    // Send the effect buffer to the pixel shader.
    m_deviceContext->PSSetConstantBuffers(2, 1, &m_effectBuffer);

    // Draw the cube.
    m_deviceContext->DrawIndexed(m_indexCount, 0, 0);
}

// Releases scene-specific resources.
void DXApp::ShutdownScene()
{
    if (m_camera)
    {
        delete m_camera;
        m_camera = nullptr;
    }

    if (m_samplerState)
    {
        m_samplerState->Release();
        m_samplerState = nullptr;
    }

    if (m_crystalTexture)
    {
        m_crystalTexture->Release();
        m_crystalTexture = nullptr;
    }

    if (m_wallTexture)
    {
        m_wallTexture->Release();
        m_wallTexture = nullptr;
    }

    if (m_floorTexture)
    {
        m_floorTexture->Release();
        m_floorTexture = nullptr;
    }

    if (m_effectBuffer)
    {
        m_effectBuffer->Release();
        m_effectBuffer = nullptr;
    }

    if (m_lightBuffer)
    {
        m_lightBuffer->Release();
        m_lightBuffer = nullptr;
    }

    if (m_matrixBuffer)
    {
        m_matrixBuffer->Release();
        m_matrixBuffer = nullptr;
    }

    if (m_inputLayout)
    {
        m_inputLayout->Release();
        m_inputLayout = nullptr;
    }

    if (m_pixelShader)
    {
        m_pixelShader->Release();
        m_pixelShader = nullptr;
    }

    if (m_vertexShader)
    {
        m_vertexShader->Release();
        m_vertexShader = nullptr;
    }

    if (m_indexBuffer)
    {
        m_indexBuffer->Release();
        m_indexBuffer = nullptr;
    }

    if (m_vertexBuffer)
    {
        m_vertexBuffer->Release();
        m_vertexBuffer = nullptr;
    }
}

// Releases all DirectX and window resources.
void DXApp::Shutdown()
{
    ShowCursor(TRUE);

    ShutdownScene();

    if (m_swapChain)
    {
        m_swapChain->SetFullscreenState(FALSE, nullptr);
    }

    if (m_depthStencilView)
    {
        m_depthStencilView->Release();
        m_depthStencilView = nullptr;
    }

    if (m_depthStencilState)
    {
        m_depthStencilState->Release();
        m_depthStencilState = nullptr;
    }

    if (m_depthStencilBuffer)
    {
        m_depthStencilBuffer->Release();
        m_depthStencilBuffer = nullptr;
    }

    if (m_renderTargetView)
    {
        m_renderTargetView->Release();
        m_renderTargetView = nullptr;
    }

    if (m_swapChain)
    {
        m_swapChain->Release();
        m_swapChain = nullptr;
    }

    if (m_deviceContext)
    {
        m_deviceContext->Release();
        m_deviceContext = nullptr;
    }

    if (m_device)
    {
        m_device->Release();
        m_device = nullptr;
    }

    if (m_hwnd)
    {
        DestroyWindow(m_hwnd);
        m_hwnd = nullptr;
    }

    UnregisterClass(L"DX11CrystalDisplayRoomWindowClass", m_hInstance);
}

// Handles Windows messages.
LRESULT CALLBACK DXApp::WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;

    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE)
        {
            PostQuitMessage(0);
            return 0;
        }
        break;
    }

    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}
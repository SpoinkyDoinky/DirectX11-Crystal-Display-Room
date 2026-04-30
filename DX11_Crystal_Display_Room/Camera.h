#pragma once

#include <windows.h>
#include <DirectXMath.h>

// DirectXMath is used for vectors and matrices.
using namespace DirectX;

class Camera
{
public:
    Camera();
    ~Camera();

    // Updates the camera position and rotation.
    // The window handle is needed so the mouse can be locked to the centre of the window.
    void Update(float moveSpeed, HWND hwnd);

    // Builds the view matrix from the camera's current position and rotation.
    void Render();

    // Returns the current view matrix so DXApp can send it to the shader.
    XMMATRIX GetViewMatrix() const;

    // Allows the camera position to be set manually.
    void SetPosition(float x, float y, float z);

    // Allows the camera rotation to be set manually.
    void SetRotation(float pitch, float yaw, float roll);

    // Returns the camera position, useful for debugging or future UI.
    XMFLOAT3 GetPosition() const;

private:
    // Updates camera rotation using the mouse.
    void UpdateMouseLook(HWND hwnd);

private:
    // Camera position in world space.
    XMFLOAT3 m_position;

    // Camera rotation in degrees.
    // x = pitch, y = yaw, z = roll.
    XMFLOAT3 m_rotation;

    // Final camera view matrix.
    XMMATRIX m_viewMatrix;

    // Used to avoid a large mouse jump on the first frame.
    bool m_firstMouseUpdate;
};
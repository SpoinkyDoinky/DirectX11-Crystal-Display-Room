#include "Camera.h"
#include <cmath>

// Constructor.
// Starts the camera slightly behind the origin, looking forward.
Camera::Camera()
{
    m_position = XMFLOAT3(0.0f, 0.0f, -6.0f);
    m_rotation = XMFLOAT3(0.0f, 0.0f, 0.0f);
    m_viewMatrix = XMMatrixIdentity();

    // Prevents the first mouse update from creating a sudden jump.
    m_firstMouseUpdate = true;
}

// Destructor.
// There are no manually allocated resources in this class.
Camera::~Camera()
{
}

// Updates the camera position and rotation.
// Mouse movement controls where the camera looks.
// WASD moves relative to the camera's yaw direction.
void Camera::Update(float moveSpeed, HWND hwnd)
{
    // Update mouse-based camera rotation first.
    UpdateMouseLook(hwnd);

    // Convert yaw to radians so movement can follow the direction the camera is facing.
    float yawRadians = m_rotation.y * 0.0174532925f;

    // Forward direction on the XZ plane.
    // Movement is kept level so looking up/down does not make the camera fly.
    XMFLOAT3 forward;
    forward.x = sinf(yawRadians);
    forward.y = 0.0f;
    forward.z = cosf(yawRadians);

    // Right direction on the XZ plane.
    XMFLOAT3 right;
    right.x = cosf(yawRadians);
    right.y = 0.0f;
    right.z = -sinf(yawRadians);

    // Move forward.
    if (GetAsyncKeyState('W') & 0x8000)
    {
        m_position.x += forward.x * moveSpeed;
        m_position.z += forward.z * moveSpeed;
    }

    // Move backward.
    if (GetAsyncKeyState('S') & 0x8000)
    {
        m_position.x -= forward.x * moveSpeed;
        m_position.z -= forward.z * moveSpeed;
    }

    // Strafe left.
    if (GetAsyncKeyState('A') & 0x8000)
    {
        m_position.x -= right.x * moveSpeed;
        m_position.z -= right.z * moveSpeed;
    }

    // Strafe right.
    if (GetAsyncKeyState('D') & 0x8000)
    {
        m_position.x += right.x * moveSpeed;
        m_position.z += right.z * moveSpeed;
    }
}

// Updates the camera rotation using mouse movement.
// The mouse is reset to the centre of the client window every frame.
// This gives the same style of control used by many first-person camera systems.
void Camera::UpdateMouseLook(HWND hwnd)
{
    // Get the size of the client area.
    RECT clientRect;
    GetClientRect(hwnd, &clientRect);

    int centreX = (clientRect.right - clientRect.left) / 2;
    int centreY = (clientRect.bottom - clientRect.top) / 2;

    // Convert the centre of the client area into screen coordinates.
    POINT centrePoint;
    centrePoint.x = centreX;
    centrePoint.y = centreY;
    ClientToScreen(hwnd, &centrePoint);

    // On the first update, place the mouse in the centre and do not rotate yet.
    if (m_firstMouseUpdate)
    {
        SetCursorPos(centrePoint.x, centrePoint.y);
        m_firstMouseUpdate = false;
        return;
    }

    // Get the current mouse position in screen coordinates.
    POINT currentMousePosition;
    GetCursorPos(&currentMousePosition);

    // Work out how far the mouse moved from the centre.
    int deltaX = currentMousePosition.x - centrePoint.x;
    int deltaY = currentMousePosition.y - centrePoint.y;

    // Mouse sensitivity.
    // Lower values make the camera turn slower.
    const float mouseSensitivity = 0.12f;

    // Apply mouse movement to yaw and pitch.
    m_rotation.y += static_cast<float>(deltaX) * mouseSensitivity;
    m_rotation.x += static_cast<float>(deltaY) * mouseSensitivity;

    // Clamp pitch so the camera cannot flip upside down.
    if (m_rotation.x > 89.0f)
    {
        m_rotation.x = 89.0f;
    }

    if (m_rotation.x < -89.0f)
    {
        m_rotation.x = -89.0f;
    }

    // Keep yaw within a clean 0-360 degree range.
    if (m_rotation.y > 360.0f)
    {
        m_rotation.y -= 360.0f;
    }

    if (m_rotation.y < 0.0f)
    {
        m_rotation.y += 360.0f;
    }

    // Reset the mouse to the centre so movement can continue endlessly.
    SetCursorPos(centrePoint.x, centrePoint.y);
}

// Builds the camera view matrix.
// The view matrix represents where the camera is and what direction it is looking.
void Camera::Render()
{
    // Default camera vectors.
    XMVECTOR up = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);
    XMVECTOR position = XMLoadFloat3(&m_position);
    XMVECTOR lookAt = XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);

    // Convert rotation from degrees to radians.
    float pitch = m_rotation.x * 0.0174532925f;
    float yaw = m_rotation.y * 0.0174532925f;
    float roll = m_rotation.z * 0.0174532925f;

    // Create a rotation matrix from the pitch, yaw, and roll values.
    XMMATRIX rotationMatrix = XMMatrixRotationRollPitchYaw(pitch, yaw, roll);

    // Rotate the look direction and up vector by the camera rotation.
    lookAt = XMVector3TransformCoord(lookAt, rotationMatrix);
    up = XMVector3TransformCoord(up, rotationMatrix);

    // Move the look target so it is relative to the current camera position.
    lookAt = XMVectorAdd(position, lookAt);

    // Create the final left-handed view matrix.
    m_viewMatrix = XMMatrixLookAtLH(position, lookAt, up);
}

// Returns the latest view matrix.
XMMATRIX Camera::GetViewMatrix() const
{
    return m_viewMatrix;
}

// Sets the camera position.
void Camera::SetPosition(float x, float y, float z)
{
    m_position = XMFLOAT3(x, y, z);
}

// Sets the camera rotation.
void Camera::SetRotation(float pitch, float yaw, float roll)
{
    m_rotation = XMFLOAT3(pitch, yaw, roll);
}

// Returns the current camera position.
XMFLOAT3 Camera::GetPosition() const
{
    return m_position;
}
#include "DXApp.h"

int WINAPI WinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPSTR lpCmdLine,
    _In_ int nCmdShow
)
{
    DXApp app;

    // Start the application.
    if (!app.Initialise(hInstance, nCmdShow))
    {
        return 0;
    }

    // Run the main render loop.
    app.Run();

    // Release all resources before closing.
    app.Shutdown();

    return 0;
}
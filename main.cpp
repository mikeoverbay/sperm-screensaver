#include "Header.h"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <windowsx.h>

#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

// Global state definitions
ID2D1Factory* g_pD2DFactory = nullptr;
ID2D1HwndRenderTarget* g_pRenderTarget = nullptr;
ID2D1SolidColorBrush* g_pBrush = nullptr;

const int TRAIL_LENGTH = 50;
const int NUM_WORMS = 200;
Worm g_worms[NUM_WORMS];
int g_screenWidth = 1920;
int g_screenHeight = 1080;

HWND g_hwnd = nullptr;
bool g_isPreview = false;
bool g_running = true;

// Initialize Direct2D
HRESULT InitializeD2D(HWND hwnd)
{
	HRESULT hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &g_pD2DFactory);
	if (FAILED(hr)) return hr;

	RECT rc;
	GetClientRect(hwnd, &rc);

	g_screenWidth = rc.right - rc.left;
	g_screenHeight = rc.bottom - rc.top;

	D2D1_SIZE_U size = D2D1::SizeU(g_screenWidth, g_screenHeight);

	hr = g_pD2DFactory->CreateHwndRenderTarget(
		D2D1::RenderTargetProperties(),
		D2D1::HwndRenderTargetProperties(hwnd, size),
		&g_pRenderTarget);

	if (FAILED(hr)) return hr;

	hr = g_pRenderTarget->CreateSolidColorBrush(
		D2D1::ColorF(D2D1::ColorF::White, 1.0f),
		&g_pBrush);

	return hr;
}

// Cleanup Direct2D
void CleanupD2D()
{
	if (g_pBrush) { g_pBrush->Release(); g_pBrush = nullptr; }
	if (g_pRenderTarget) { g_pRenderTarget->Release(); g_pRenderTarget = nullptr; }
	if (g_pD2DFactory) { g_pD2DFactory->Release(); g_pD2DFactory = nullptr; }
}

// Initialize 25 worms at random positions
void InitializeWorms()
{
	for (int w = 0; w < NUM_WORMS; w++)
	{
		float startX = (rand() % g_screenWidth);
		float startY = (rand() % g_screenHeight);
		float angle = (rand() % 360);
		float speed = 2.0f + (rand() % 30) / 10.0f;  // Speed 2-5

		g_worms[w].hue = (w * 360.0f / NUM_WORMS);  // Spread hues evenly
		g_worms[w].speed = speed;
		g_worms[w].currentAngle = angle;
		g_worms[w].angularVelocity = (rand() % 100 - 50) / 20.0f;  // -2.5 to 2.5 degrees per frame
		g_worms[w].framesUntilNewArc = 60 + (rand() % 120);  // 60-180 frames per arc

		// Initialize trail
		float rad = angle * 3.14159f / 180.0f;
		for (int i = 0; i < TRAIL_LENGTH; i++)
		{
			g_worms[w].trail[i].x = startX;
			g_worms[w].trail[i].y = startY;
			g_worms[w].trail[i].vx = std::cos(rad) * speed;
			g_worms[w].trail[i].vy = std::sin(rad) * speed;
		}
	}
}

// Update all worm physics
void UpdateWorms()
{
	for (int w = 0; w < NUM_WORMS; w++)
	{
		Point& head = g_worms[w].trail[0];

		// Update angle along the arc
		g_worms[w].currentAngle += g_worms[w].angularVelocity;

		// Normalize angle to 0-360
		while (g_worms[w].currentAngle < 0) g_worms[w].currentAngle += 360.0f;
		while (g_worms[w].currentAngle >= 360.0f) g_worms[w].currentAngle -= 360.0f;

		// Calculate velocity from current angle
		float rad = g_worms[w].currentAngle * 3.14159f / 180.0f;
		head.vx = std::cos(rad) * g_worms[w].speed;
		head.vy = std::sin(rad) * g_worms[w].speed;

		// Move the head
		head.x += head.vx;
		head.y += head.vy;

		// Bounce off walls by flipping angle
		if (head.x < 0 || head.x > g_screenWidth)
		{
			g_worms[w].currentAngle = 180.0f - g_worms[w].currentAngle;
		}
		if (head.y < 0 || head.y > g_screenHeight)
		{
			g_worms[w].currentAngle = 360.0f - g_worms[w].currentAngle;
		}

		// Clamp to screen
		if (head.x < 0.0f) head.x = 0.0f;
		if (head.x > g_screenWidth) head.x = (float)g_screenWidth;
		if (head.y < 0.0f) head.y = 0.0f;
		if (head.y > g_screenHeight) head.y = (float)g_screenHeight;

		// Shift trail back
		for (int i = TRAIL_LENGTH - 1; i > 0; i--)
		{
			g_worms[w].trail[i] = g_worms[w].trail[i - 1];
		}

		// Update arc - pick new turn rate when arc expires
		g_worms[w].framesUntilNewArc--;
		if (g_worms[w].framesUntilNewArc <= 0)
		{
			g_worms[w].angularVelocity = (rand() % 100 - 50) / 20.0f;  // -2.5 to 2.5 degrees per frame
			g_worms[w].framesUntilNewArc = 60 + (rand() % 120);  // 60-180 frames per arc
		}
	}
}

// Render the scene
void Render()
{
	if (!g_pRenderTarget)
	{
		// Fallback: paint black
		if (g_hwnd)
		{
			HDC hdc = GetDC(g_hwnd);
			if (hdc)
			{
				RECT rc;
				GetClientRect(g_hwnd, &rc);
				FillRect(hdc, &rc, (HBRUSH)GetStockObject(BLACK_BRUSH));
				ReleaseDC(g_hwnd, hdc);
			}
		}
		return;
	}

	g_pRenderTarget->BeginDraw();

	// Clear with black background
	g_pRenderTarget->Clear(D2D1::ColorF(D2D1::ColorF::Black, 1.0f));

	// Draw all 25 worms
	for (int w = 0; w < NUM_WORMS; w++)
	{
		float baseHue = g_worms[w].hue;

		// Draw trail points (sperm-like with tapered tail)
		for (int i = 0; i < TRAIL_LENGTH; i++)
		{
			float alpha = 1.0f - (float)i / (float)TRAIL_LENGTH;
			// Head is 10px diameter (5 radius), tapers to near zero
			float radius = 5.0f * (1.0f - (float)i / (float)TRAIL_LENGTH);

			// HSV to RGB conversion for hue-based coloring
			float hue = (baseHue + i * 2.0f) / 360.0f;
			float h = hue * 6.0f;
			float c = alpha * 0.8f;
			float x = c * (1.0f - std::abs(std::fmod(h, 2.0f) - 1.0f));

			float r = 0.0f, g = 0.0f, b = 0.0f;
			if (h < 1.0f) { r = c; g = x; }
			else if (h < 2.0f) { r = x; g = c; }
			else if (h < 3.0f) { g = c; b = x; }
			else if (h < 4.0f) { g = x; b = c; }
			else if (h < 5.0f) { r = x; b = c; }
			else { r = c; b = x; }

			g_pBrush->SetColor(D2D1::ColorF(r, g, b, alpha * 0.7f));

			D2D1_ELLIPSE circle = D2D1::Ellipse(
				D2D1::Point2F(g_worms[w].trail[i].x, g_worms[w].trail[i].y),
				radius,
				radius
			);

			g_pRenderTarget->FillEllipse(circle, g_pBrush);
		}

		// Draw connecting lines for this worm
		for (int i = 0; i < TRAIL_LENGTH - 1; i++)
		{
			float alpha = 1.0f - (float)i / (float)TRAIL_LENGTH;
			float hue = (baseHue + i * 2.0f) / 360.0f;
			float h = hue * 6.0f;
			float c = alpha * 0.5f;
			float x = c * (1.0f - std::abs(std::fmod(h, 2.0f) - 1.0f));

			float r = 0.0f, g = 0.0f, b = 0.0f;
			if (h < 1.0f) { r = c; g = x; }
			else if (h < 2.0f) { r = x; g = c; }
			else if (h < 3.0f) { g = c; b = x; }
			else if (h < 4.0f) { g = x; b = c; }
			else if (h < 5.0f) { r = x; b = c; }
			else { r = c; b = x; }

			g_pBrush->SetColor(D2D1::ColorF(r, g, b, alpha * 0.3f));

			g_pRenderTarget->DrawLine(
				D2D1::Point2F(g_worms[w].trail[i].x, g_worms[w].trail[i].y),
				D2D1::Point2F(g_worms[w].trail[i + 1].x, g_worms[w].trail[i + 1].y),
				g_pBrush,
				1.5f
			);
		}
	}

	g_pRenderTarget->EndDraw();
}

// Main window procedure
LRESULT CALLBACK ScreenSaverProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg)
	{
	case WM_CREATE:
		{
			g_hwnd = hwnd;
			HRESULT hr = InitializeD2D(hwnd);
			if (FAILED(hr))
			{
				// D2D init failed, but continue anyway
				return 0;
			}
			InitializeWorms();
			SetCapture(hwnd);
			SetTimer(hwnd, 1, 16, nullptr); // ~60 FPS
		}
		return 0;

	case WM_PAINT:
		{
			PAINTSTRUCT ps;
			BeginPaint(hwnd, &ps);
			UpdateWorms();
			Render();
			EndPaint(hwnd, &ps);
		}
		return 0;

	case WM_TIMER:
		UpdateWorms();
		Render();
		InvalidateRect(hwnd, nullptr, FALSE);
		return 0;

	case WM_DESTROY:
		KillTimer(hwnd, 1);
		CleanupD2D();
		ReleaseCapture();
		ShowCursor(TRUE);
		PostQuitMessage(0);
		return 0;

	case WM_ERASEBKGND:
		return 1; // Prevent background erase

	case WM_KEYDOWN:
		if (wParam == VK_ESCAPE)
		{
			PostMessage(hwnd, WM_DESTROY, 0, 0);
		}
		return 0;

	case WM_LBUTTONDOWN:
	case WM_RBUTTONDOWN:
	case WM_MBUTTONDOWN:
		PostMessage(hwnd, WM_DESTROY, 0, 0);
		return 0;


	default:
		return DefWindowProc(hwnd, msg, wParam, lParam);
	}
}

// Entry point
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	srand((unsigned)time(nullptr));

	// Register window class
	WNDCLASS wc = {};
	wc.lpfnWndProc = ScreenSaverProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = L"TrailScreenSaver";
	wc.hCursor = nullptr; // Hide cursor
	wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
	wc.style = CS_HREDRAW | CS_VREDRAW;

	if (!RegisterClass(&wc))
		return 1;

	// Get screen dimensions
	int screenWidth = GetSystemMetrics(SM_CXSCREEN);
	int screenHeight = GetSystemMetrics(SM_CYSCREEN);

	// Create fullscreen window
	HWND hwnd = CreateWindowEx(
		WS_EX_TOPMOST,
		L"TrailScreenSaver",
		L"Trail Screen Saver",
		WS_POPUP | WS_VISIBLE,
		0, 0,
		screenWidth, screenHeight,
		nullptr, nullptr,
		hInstance, nullptr
	);

	if (!hwnd)
		return 1;

	// Bring window to front and focus
	SetForegroundWindow(hwnd);
	SetFocus(hwnd);

	// Hide cursor
	ShowCursor(FALSE);

	// Message loop
	MSG msg = {};
	bool running = true;
	while (running)
	{
		if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT)
				running = false;
			else
			{
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
		}

		// Always render
		UpdateWorms();
		Render();
	}

	// Show cursor
	//ShowCursor(TRUE);
	DestroyWindow(hwnd);

	return 0;
}

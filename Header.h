#pragma once

#include <windows.h>
#include <d2d1.h>

// Trail point with velocity
struct Point
{
	float x;
	float y;
	float vx;
	float vy;
};

// Worm with full trail
struct Worm
{
	Point trail[50];           // 50-point trail
	float hue;                 // Color hue (0-360)
	float speed;               // Movement speed
	float currentAngle;        // Current direction (0-360 degrees)
	float angularVelocity;     // Degrees to turn per frame (positive = left turn, negative = right turn)
	int framesUntilNewArc;     // Frames before picking new arc
};

// Global state
extern ID2D1Factory* g_pD2DFactory;
extern ID2D1HwndRenderTarget* g_pRenderTarget;
extern ID2D1SolidColorBrush* g_pBrush;

extern const int TRAIL_LENGTH;
extern const int NUM_WORMS;
extern Worm g_worms[];
extern int g_screenWidth;
extern int g_screenHeight;

extern HWND g_hwnd;
extern bool g_isPreview;

// Function declarations
HRESULT InitializeD2D(HWND hwnd);
void CleanupD2D();
void InitializeWorms();
void UpdateWorms();
void Render();
LRESULT CALLBACK ScreenSaverProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

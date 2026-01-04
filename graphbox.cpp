#include "stdafx.h"
#include <math.h>
#include "resource.h"

int w, h;
int bw = 159;
int bh = 54;
int nFrame, nZoom;

int     yTab[400];
long    cosTab[256];
long    sinTab[256];
long    scaleTab[128];

HDC hBackDC;
HBITMAP hBitmap;
RECT rect;
HBITMAP myBitmap;
HDC hBitmapDC;

LRESULT BoxWndProc(HWND, UINT, WPARAM, LPARAM);
void    gfxInitTables();
BOOL bEffects;

void LoadConfig() {
	char *key = "Software\\AGAiN";
	HKEY hKey;
	DWORD lType = REG_DWORD, lData = 0, lcbData = 0;

	if(RegOpenKeyEx(HKEY_CURRENT_USER, key, 0, KEY_READ, &hKey) != ERROR_SUCCESS) {
		bEffects = true;
		return;
	}

	lcbData = 4;
	if(RegQueryValueEx(hKey, "EnableVisualEffects", NULL, &lType, (LPBYTE) &lData, &lcbData) != ERROR_SUCCESS) {
		bEffects = true;
		return;
	}

	RegCloseKey(hKey);

	if(lData == 0) {
		bEffects = false;
	} else {
		bEffects = true;
	}

	return;
}

void SaveConfig() {
	char *key = "Software\\AGAiN";
	HKEY hKey;
	DWORD lType = REG_DWORD, lData = 0, lcbData = 0;

	if(RegCreateKeyEx(HKEY_CURRENT_USER, key, NULL, NULL, REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS,
		NULL, &hKey, NULL) != ERROR_SUCCESS) {
			return;
		}

	RegSetValueEx(hKey, "EnableVisualEffects", NULL, REG_DWORD, (LPBYTE) &bEffects, 4);
	RegCloseKey(hKey);

	return;
}

void GraphInit(HWND hWnd) {
	SetWindowLong(hWnd, GWLP_WNDPROC, (LONG) BoxWndProc);

	GetClientRect(hWnd, &rect);
	w = rect.right;
	h = rect.bottom;

	HDC hdc = GetDC(hWnd);
	hBackDC = CreateCompatibleDC(hdc);
	hBitmap = CreateCompatibleBitmap(hdc, w+1, h+1);

	SelectObject(hBackDC, hBitmap);
	SelectObject(hBackDC, GetStockObject(BLACK_BRUSH));
	SelectObject(hBackDC, GetStockObject(BLACK_PEN));

	Rectangle(hBackDC, 0, 0, w, h);
	ReleaseDC(hWnd, hdc);

	myBitmap = LoadBitmap(GetModuleHandle(0), MAKEINTRESOURCE(IDB_BITMAP1));
	if(myBitmap) {
		hBitmapDC = CreateCompatibleDC(hBackDC);
		SelectObject(hBitmapDC, myBitmap);
	}

	gfxInitTables();

	LoadConfig();
	SaveConfig();

	SetTimer(hWnd, 666, 30, NULL);
	nFrame = 0;
}

void    gfxInitTables()
{
    int     i;
    float   scale;

    for (i=0; i<256; i++) {
        cosTab[i] = (long) (cos((6.28/256)*i) * 1024);
        sinTab[i] = (long) (sin((6.28/256)*i) * 1024);
    }

    for (i=0; i<400; i++) {
        yTab[i] = i * w;
    }

    scale = 1.0/64.0;
    for (i=0; i<128; i++) {
        scaleTab[i] = (long) (scale * 1024);
        scale += 1.0/64.0;
    }
}

void gfxRotateImage(HDC hBitmap, HDC hScreen, int angle, int scale) {
	long c, s;
	int ys, yc;
	int x, y;
	int xT, yT;

	c = cosTab[255 - angle];
	s = sinTab[255 - angle];

	Rectangle(hScreen, 0, 0, w, h);

	int w2 = w/2;
	int h2 = h/2;
	int bw2 = bw/2;
	int bh2 = bh/2;

	for(y = -(h2); y<h2; y++) {
		ys = (y * s >> 10);
		yc = (y * c >> 10);
		for(x = -(w2); x < (w2); x++) {
			// x' = cos(x)-sin(y) * scaleRatio;
			xT = ((((x * c) >> 10) - ys) * scaleTab[scale]) >> 10;
			// y' = sin(x)+cos(y) * scaleRatio;
			yT = ((((x * s) >> 10) + yc) * scaleTab[scale]) >> 10;

			if(xT > -(w2) && xT < w2 && yT > -(h2) && yT < h2) {
				BitBlt(hScreen, x+w2, y+h2, 1, 1, hBitmap, xT + (bw2), yT + (bh2), SRCCOPY);
			}
		}
	}
}

int nZoomDir;
void DisplayNextFrame() {
	if(!nFrame) {

		nFrame = 0;
	} else {
		if(nFrame == 256/3) {
			nFrame = 0;
		}

		if(nZoom == 100) {
			nZoomDir = -1;
		} else if (nZoom == 0) {
			nZoomDir = 1;
		}

		gfxRotateImage(hBitmapDC, hBackDC, nFrame * 3, nZoom);
		nZoom += nZoomDir * 2;
	}

	nFrame++;
	return;
}

LRESULT OptionsWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	switch(uMsg) {
		case WM_INITDIALOG:
			if(bEffects) {
				CheckDlgButton(hWnd, IDC_CHECK1, true);
			} else {
				CheckDlgButton(hWnd, IDC_CHECK1, false);
			}

			break;
		case WM_COMMAND:
			int r;
			r = LOWORD(wParam);

			if(r == IDCANCEL) {
				EndDialog(hWnd, 0);
			} else if(r == IDOK) {
				bool check = IsDlgButtonChecked(hWnd, IDC_CHECK1) == 1;
				if(check) {
					bEffects = true;
				} else {
					bEffects = false;
					nFrame = 0;
					nZoom = 0;
				}

				SaveConfig();
				EndDialog(hWnd, 0);
			}
			break;
		default:
			return 0;
	}

	return 0;
}

LRESULT BoxWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	switch(uMsg) {
        case WM_PAINT:
			HDC hdc;
			PAINTSTRUCT ps;

			hdc = BeginPaint(hWnd, &ps);
			if(!bEffects) {
				SelectObject(hBackDC, GetStockObject(BLACK_BRUSH));
				SelectObject(hBackDC, GetStockObject(BLACK_PEN));
				Rectangle(hBackDC, 0, 0, w, h);
				BitBlt(hBackDC, w/2-bw/2, h/2-bh/2, bw, bh, hBitmapDC, 0, 0, SRCCOPY);
			}

			BitBlt(hdc, 0, 0, w, h, hBackDC, 0, 0, SRCCOPY);
			EndPaint(hWnd, &ps);

			break;
		case WM_LBUTTONDOWN:
			DialogBox(GetModuleHandle(0), MAKEINTRESOURCE(IDD_OPTIONS), GetParent(hWnd), (DLGPROC) OptionsWndProc);
			break;
		case WM_TIMER:
			if(LOWORD(wParam) == 666) {
				if(bEffects) {
					DisplayNextFrame();
				}

				InvalidateRect(hWnd, &rect, false);
				UpdateWindow(hWnd);
				ValidateRect(hWnd, &rect);
			}
			break;

		default:
			return DefWindowProc(hWnd, uMsg, wParam, lParam);
	}

	return 0;	
}

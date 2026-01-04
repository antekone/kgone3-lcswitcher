#include "stdafx.h"
#include "kgone3.h"
#define MAX_LOADSTRING 100

#include <iostream>
#include <string>

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);

bool b_thread_1_running;
bool b_got_exception;

extern int __stdcall GenerateSerial(char *, char *, char *);
extern bool __stdcall InitNode(HWND);
extern bool __stdcall DeinitNode();

int APIENTRY WinMain(HINSTANCE hInstance,
                     HINSTANCE hPrevInstance,
                     LPTSTR    lpCmdLine,
                     int       nCmdShow)
{
#if !defined _DEBUG
	IF_NBPX(CreateThread) {
		CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)Bpx_Checker_Thread_1, NULL, NULL, &tid[0]);
	}
#endif

	IF_NBPX(DialogBoxParam) {
		DialogBox(hInstance, MAKEINTRESOURCE(IDD_MAINDIALOG), NULL, (DLGPROC) WndProc);
	}

	DeinitNode();
    return 0;
}

extern void GraphInit(HWND);
bool GetText(HWND hWnd, int id, char *pPtr) {
	GetDlgItemText(hWnd, id, pPtr, 256);
	return true;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	PAINTSTRUCT ps;
	HDC hdc;

	switch (message) 
	{
	case WM_INITDIALOG:
		if(!InitNode(hWnd)) {
			PostQuitMessage(0);
		}

		GraphInit(GetDlgItem(hWnd, IDC_BOX));

#if defined IDC_NAME
		SetFocus(GetDlgItem(hWnd, IDC_NAME));
#endif

#if defined IDC_COMPANY
        SetFocus(GetDlgItem(hWnd, IDC_COMPANY));
#endif
		break;
	case WM_COMMAND:
		int r;
		r = LOWORD(wParam);
		if(r == IDC_ABOUT) {
			DialogBox(GetModuleHandle(0), MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, (DLGPROC) About);
		}
		else if(r == IDOK) {
			char *lpName = NULL, *lpCompany = NULL, *lpSerial = NULL;

#if defined IDC_NAME
			lpName = new char [256];
			if(!GetText(hWnd, IDC_NAME, lpName)) {
				return 0;
			}
#endif

#if defined IDC_COMPANY
			lpCompany = new char [256];
			if(!GetText(hWnd, IDC_COMPANY, lpCompany)) {
				return 0;
			}
#endif

#if defined IDC_SERIAL
			lpSerial = new char [256];
			if(lpSerial) {
				memset(lpSerial, 0, 256);
			}
#endif
			
			/////////////////////////////////////////////////////////

            GenerateSerial(lpName, lpCompany, lpSerial);
			
			/////////////////////////////////////////////////////////

#if defined IDC_NAME
            delete [] lpName;
#endif

#if defined IDC_COMPANY
            SetDlgItemText(hWnd, IDC_COMPANY, lpCompany);
            delete [] lpCompany;
#endif

#if defined IDC_SERIAL
            SetDlgItemText(hWnd, IDC_SERIAL, lpSerial);
			delete [] lpSerial;
#endif

		} else if(r == IDCANCEL) {
			EndDialog(hWnd, 0);
		}
		break;
	case WM_PAINT:
		hdc = BeginPaint(hWnd, &ps);
		EndPaint(hWnd, &ps);
		break;
	case WM_MOUSEMOVE:
		break;
	case WM_CLOSE:
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	default:
		return 0;
	}
	return 0;
}

LRESULT CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
	case WM_INITDIALOG:
		return TRUE;
	case WM_COMMAND:
		if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL) 
		{
			EndDialog(hDlg, LOWORD(wParam));
			return TRUE;
		} 

		break;
	}
	return FALSE;
}

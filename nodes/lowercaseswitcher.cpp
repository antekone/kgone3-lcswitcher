#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <iostream>
#include <string>
using namespace std;

#include "../resource.h"

char *lpProgramName = "Lower Case Switcher";

bool validate(string s) {
	int sum = 0;
	for(int i=0; i<(int) s.length(); i++) {
		sum += s[i];
	}

	return (bool) (sum & 1);
}

int __stdcall GenerateSerial(char *lpName, char *lpCompany, char *lpBuf)
{
	string serial;
	while(true) {
		serial = "";
		for(int i=0; i<13; i++) {
			serial += (rand() % 10) + '0';
		}

		int sum = 0;
		for(int i=0; i<13; i++) {
			sum += serial[i];
		}

		if(sum & 1) {
			serial.erase(12);
			serial += '1';
		}

		if(!validate(serial)) {
			break;
		} else {
			continue;
		}
	}

	strcpy(lpBuf, serial.c_str());
	return 0;
}

bool __stdcall InitNode(HWND hWnd)
{
	srand(GetTickCount());

	SetDlgItemText(hWnd, IDC_HEADER, lpProgramName);
	SetDlgItemText(hWnd, IDC_NAME, "(name not needed)");
	SetDlgItemText(hWnd, IDC_COMPANY, "(company not needed)");
	EnableWindow(GetDlgItem(hWnd, IDC_COMPANY), false);
	EnableWindow(GetDlgItem(hWnd, IDC_NAME), false);
	//SendDlgItemMessage(hWnd, IDC_NAME, EM_SETSEL, 0, -1);

	SetFocus(GetDlgItem(hWnd, IDC_SERIAL));

	return true;
}

bool __stdcall DeinitNode() 
{
	return true;
}

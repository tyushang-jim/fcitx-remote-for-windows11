#include "stdafx.h"

#include <string.h>
#include <Windows.h>

#define EN_US 0x0409
#define ZH_CN 0x0804

/*
*  Check if current keyboard layout is English.
*/
bool IsEnglish() {
    HKL hkl = GetKeyboardLayout(
        GetWindowThreadProcessId(GetForegroundWindow(), NULL)
    );
    WORD layoutId = LOWORD(hkl);
    return layoutId == EN_US;
}

void ToggleEnglishOrNot(bool EnglishOrNot) {
    if (EnglishOrNot) {
        // Set KeyboardLayout to English.
		PostMessage(GetForegroundWindow(), WM_INPUTLANGCHANGEREQUEST, 0, EN_US);
    } else {
        // Set KeyboardLayout to Non English.
		if (IsEnglish()) {
			PostMessage(GetForegroundWindow(), WM_INPUTLANGCHANGEREQUEST, 
                INPUTLANGCHANGE_FORWARD, HKL_NEXT);
        }
	}
}

int _tmain(int argc, _TCHAR* argv[]) {
    if (argc > 1) {
        if (!_tcscmp(argv[1], _T("-c"))) {
            ToggleEnglishOrNot(true);   // For emacs/fcitx, Toggle english if 1st arg is "-c";
        } else if (!_tcscmp(argv[1], _T("-o"))) {
            ToggleEnglishOrNot(false);  // For emacs/fcitx, Toggle non english if 1st arg is "-o" ;
        } else if (!_tcscmp(argv[1], _T("1"))) {
            ToggleEnglishOrNot(true);   // For vscode, Toggle english if 1st arg is "1";
        } else if (!_tcscmp(argv[1], _T("2"))) {
            ToggleEnglishOrNot(false);  // For vscode, Toggle non english if 1st arg is "2";
        }
    } else {  // if no arg, print 1 for english, 2 for non english.
        const char* text = IsEnglish() ? "1\n" : "2\n";
        DWORD written;
        WriteFile(GetStdHandle(STD_OUTPUT_HANDLE), text, 2, &written, NULL);
    }

    return 0;
}





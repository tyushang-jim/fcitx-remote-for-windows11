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
    }
    else {
        // Set KeyboardLayout to Non English.
		if (IsEnglish()) {
			PostMessage(GetForegroundWindow(), WM_INPUTLANGCHANGEREQUEST, 
                INPUTLANGCHANGE_FORWARD, HKL_NEXT);
        }
	}
}

int _tmain(int argc, _TCHAR* argv[]) {
    if (argc > 1) {
        // Toggle english if 1st arg is "-c";
        if (!_tcscmp(argv[1], _T("-c"))) {
            ToggleEnglishOrNot(true);
        }
        // Toggle non english if 1st arg is "-o" ;
        else if (!_tcscmp(argv[1], _T("-o"))) {
            ToggleEnglishOrNot(false);
        }
    } else {  // if no arg, print current keyboard layout.
        const char* text = IsEnglish() ? "English\n" : "Chinese\n";
        DWORD written;
        WriteFile(GetStdHandle(STD_OUTPUT_HANDLE), text, static_cast<DWORD>(strlen(text)), &written, NULL);
    }

    return 0;
}





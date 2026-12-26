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

/*
fcitx(https://github.com/cute-jumper/fcitx.el) 的调用规范是:
- 调用 ~fcitx-remote.exe~ 获取当前输入法状态: "1" means English; "2" means NonEnglish(say Chinese);
- 调用 ~fcitx-remote.exe -c~ 直接切换到 English;
- 调用 ~fcitx-remote.exe -o~ 切换到 NonEnglish;

所以本程序里面不能随便更改 调用参数 和 返回参数, 但可以新增参数. 本程序新增参数 "1" 和 "2" 来适配 vscode 的调用.
*/
int main(int argc, char* argv[]) {
    if (argc > 1) {
        char option = argv[1][0];
        if (option == '-') {  // Skip "-"
            option = argv[1][1];
        }
        switch (option) {
            case 'c':  // For emacs/fcitx, Toggle english if 1st arg is "-c";
            case '1':  // For vscode, Toggle english if 1st arg is "1";
                ToggleEnglishOrNot(true);
                break;
            case 'o':  // For emacs/fcitx, Toggle non english if 1st arg is "-o" ;
            case '2':  // For vscode, Toggle non english if 1st arg is "2";
                ToggleEnglishOrNot(false);
                break;
        }
    } else {  // if no arg, print 1 for english, 2 for non english.
        // Use windows internal api to save space, <iostream> will make exe bigger.
        const char* res = IsEnglish() ? "1\n" : "2\n";
        WriteFile(GetStdHandle(STD_OUTPUT_HANDLE), res, 2, NULL, NULL);
    }

    return 0;
}





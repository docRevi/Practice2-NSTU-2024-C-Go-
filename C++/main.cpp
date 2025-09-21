#include <iostream>
#include <gmpxx.h>

#include "menuUtils.h"

using namespace std;

int main() {
    cin.exceptions(ios::failbit);
    clearConsole();
    while (true) {
        Program program = getUserChoice(MenuMode::StartMenu);
        clearConsole();

        auto mode = static_cast<MenuMode>(program);
        produceProgram(program, mode);

        if (program == Program::ExitProgram) {
            clearConsole();
            return 0;
        }
    }
}

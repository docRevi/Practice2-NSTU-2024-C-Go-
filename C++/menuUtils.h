#ifndef MENUUTILS_H
#define MENUUTILS_H

#include <string>

enum class Program {
    ExitProgram,
    ExpModuleProgram,
    ModInverse1Program,
    ModInverse2Program,
    ShamirEncryptionProgram,
    DiophantineProgram,
    AttackSimulationsProgram
};

enum class MenuMode {
    StartMenu,
    ExpModuleMenu,
    ModInverse1Menu,
    ModInverse2Menu,
    ShamirEncryptionMenu,
    DiophantineMenu,
    AttackSimulationsMenu,
};

using namespace std;

void showMenu(MenuMode mode);
Program getUserChoice(MenuMode choice);
void userInputError(const string errorText);
void produceProgram(Program program, MenuMode mode);
void clearConsole();

#endif //MENUUTILS_H

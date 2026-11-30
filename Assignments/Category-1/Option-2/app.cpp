// Option 2 part of Assignments/Category-1

#include "Classes/TPlayerMenu.h"

int RunApp(int argc, char* argv[]) {
    TPlayerMenu* playerMenu = new TPlayerMenu();
    while (true) {
        playerMenu->MainMenu();
    }

    return 0;
}
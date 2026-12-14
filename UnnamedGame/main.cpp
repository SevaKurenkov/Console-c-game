#include "GameApplication.h"

#include "ConsoleStyle.h"
#include "MainMenu.h"

int GameApplication::Run() {
    InitConsole();
    MainMenu menu;
    menu.Run();
    return 0;
}

int main() {
    GameApplication app; //создаём обьект игры
    return app.Run(); //запускаем игру
}

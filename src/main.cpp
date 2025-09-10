#include "game.h"


int main(int, char*[])
{

    log "Main function started!\n\n";
    foreach ( ConfigFlags flags  : Settings::FLAGS ) {
        SetConfigFlags(flags);
    }
    InitWindow(win_w, win_h, "");
    log "Window initialized!\n\n\n";

    SetTargetFPS(targetFPS);
    fps = targetFPS;
    dt = 1.f / targetFPS;

    SETUP();
    log "SETUP complete!\n\n\n";


    log "Game loop started!\n\n\n\n";

    while (!WindowShouldClose())
    {
        fps = GetFPS();
        dt = 1.0 / fps;

        SetWindowTitle(std::to_string(fps).c_str());

        win_w = GetScreenWidth();
        win_h = GetScreenHeight();

        UPDATE();
    }

    log "\nClean-Up started\n\n\n";
    CLEAN();
    
    log "Cleaned-up ";
    CloseWindow();
    log "Window Closed!\n\n";

}
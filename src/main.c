
#include <raylib.h>
#include "graphics.h"

void Mainloop()
{
    InitWindow(32 * 20, 32 * 20, "Test");
    Player player = GridToGlobalCentered(7, 4);

    InitSimulation();
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLACK);
        DrawSimulationGrid();
        DrawPlayer(&player);
        EndDrawing();
    }
    CloseWindow();
}


int main(int argc, char * argv[])
{
    //TEMP
    Mainloop();
    return 0;
}
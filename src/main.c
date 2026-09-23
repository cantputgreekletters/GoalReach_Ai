
#include <raylib.h>
#include "graphics.h"

int steps = 0;
int WindowSize = 32 * 20;

void DrawTelemetry()
{
    DrawText(
        TextFormat("Steps: %d", steps),
        WindowSize,
        0,
        16,
        WHITE
    );
}

void Mainloop()
{
    InitWindow(WindowSize + 100, WindowSize, "Test");
    Player player;
    player.x = 5;
    player.y = 6;

    InitSimulation();
    while (!WindowShouldClose())
    {
        //Update
        steps ++;
        //
        BeginDrawing();
        ClearBackground(BLACK);
        DrawSimulationGrid();
        DrawPlayer(&player);
        DrawTelemetry();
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
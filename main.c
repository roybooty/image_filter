#include <raylib.h>

typedef struct {
    float x;
    int pipeW;
    int pipeH;
} Pipe;

int main(void) {
    const int screenWidth = 500;
    const int screenHeight = 800;
    
    // 1. Adjusted Bird Start (further left)
    int birdX = 100; 
    float birdY = 400;
    float gravity = 0.5f;
    float velocity = 0.0f; // Start at 0 so it doesn't fall instantly
    int radius = 20;
    
    // 2. Adjusted Gap (400 is very large, 200 is standard)
    int vertical_gap = 200; 

    Pipe myP = { (float)screenWidth, 80, GetRandomValue(100, 400) };

    InitWindow(screenWidth, screenHeight, "flappy bird");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        // --- PHYSICS & INPUT ---
        if (IsKeyPressed(KEY_SPACE)) velocity = -8.0f;

        velocity += gravity;
        birdY += velocity;
        myP.x -= 3.0f;

        // Reset Pipe
        if (myP.x < -myP.pipeW) {
            myP.x = (float)screenWidth;
            myP.pipeH = GetRandomValue(100, 400); 
        }

        // Create the Vector for collision AFTER birdY has changed
        Vector2 birdCenter = { (float)birdX, birdY };

        // --- COLLISION CHECKS ---
        
        // Top Pipe Rectangle
        Rectangle topRec = { myP.x, 0, (float)myP.pipeW, (float)myP.pipeH };
        
        // Bottom Pipe Rectangle
        int bottomPipeY = myP.pipeH + vertical_gap;
        Rectangle bottomRec = { myP.x, (float)bottomPipeY, (float)myP.pipeW, (float)screenHeight - bottomPipeY };

        // Check Pipe Collisions
                // --- DRAWING ---
        BeginDrawing();
            ClearBackground(BLACK);
            if (CheckCollisionCircleRec(birdCenter, (float)radius, topRec) || 
            CheckCollisionCircleRec(birdCenter, (float)radius, bottomRec)) {
            // Instead of closing, you could reset birdY = 400 here
           DrawText("Game Over. punk", screenWidth/2, screenHeight/2, 80, RED);

          birdY = 400; 
            return 0;
        }

        // Check Floor/Ceiling
        if (birdY >= screenHeight || birdY <= 0) {
            DrawText("Game Over. punk", screenWidth/2, screenHeight/2, 80, RED);
            return 0;
        }


            
            DrawCircle(birdX, (int)birdY, radius, DARKBLUE);
            
            // Draw Pipes
            DrawRectangleRec(topRec, RAYWHITE);
            DrawRectangleRec(bottomRec, RAYWHITE);
            
        EndDrawing();
    }

    CloseWindow();
    return 0;
}


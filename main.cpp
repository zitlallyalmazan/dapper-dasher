#include "raylib.h"

struct AnimData
{
    Rectangle rec;
    Vector2 pos;
    int frame;
    float updateTime;
    float runningTime;
};

int main() 
{
    // window dimensions
    const int windowWidth{512};
    const int windowHeight{380};
    // intialize the window
    InitWindow(windowWidth, windowHeight, "my dasher mini game");

    // acceleration due to gravity (pixels/s)/s
    const int gravity{1'000};

    // nebula variables
    Texture2D nebula = LoadTexture("textures/12_nebula_spritesheet.png");

    // AnimData for nebula
    AnimData nebData{ 
        {0, 0, nebula.width / 8.0f, nebula.height / 8.0f}, // Rectangle rec
        {windowWidth, windowHeight - nebula.height/8}, // Vector2 pos
        0, // int frame 
        1.0 /12.0, // float updateTime
        0  // float runningTime
    };

    // AnimData for second nebula
    AnimData neb2Data{
        {0, 0, nebula.width / 8.0f, nebula.height / 8.0f}, // Rectangle rec for second nebula
        {windowWidth + 300, windowHeight - nebula.height/8}, // Vector2 pos for second nebula
        0, // int frame for second nebula
        1.0 / 16.0, // float updateTime for second nebula
        0 // float runningTime for second nebula
    };

    // nebula x velocity (pixels/second)
    int nebVel{-200};

    // scary variables
    Texture2D scarfy = LoadTexture("textures/scarfy.png");
    AnimData scarfyData;
    scarfyData.rec.width = scarfy.width/6;
    scarfyData.rec.height = scarfy.height;
    scarfyData.rec.x = 0;
    scarfyData.rec.y = 0;
    scarfyData.pos.x = windowWidth/2 - scarfyData.rec.width/2;
    scarfyData.pos.y = windowHeight - scarfyData.rec.height;
    scarfyData.frame = 0;
    scarfyData.updateTime = 1.0 / 12.0;
    scarfyData.runningTime = 0.0;

    int velocity{0};

    // is the rectangle in the air
    bool isInAir{};

    // jump velocity - pixels/second
    const int jumpVal{-600};

    SetTargetFPS(60);
    while (!WindowShouldClose()) 
    {
        // start drawing
        BeginDrawing();
        ClearBackground(PINK);

        // Delta time (time since last frame)
        float dT{ GetFrameTime() };

        // ground check
        if (scarfyData.pos.y >= windowHeight - scarfyData.rec.height)
        {
            // rectangle is on the ground
            velocity = 0;
            isInAir = false;
        }
        else
        {
             // apply gravity - rectangle is in the air
            velocity += gravity * dT;
            isInAir = true;
        };


        if (IsKeyPressed(KEY_SPACE) && !isInAir) 
        {
            // jump check
            velocity += jumpVal;
        };

        // update nebula position
        nebData.pos.x += nebVel * dT;

        // update the second nebula's position
        neb2Data.pos.x += nebVel * dT; 
        
        // update scarfy position
        scarfyData.pos.y += velocity * dT;

        // update scarfy's animation frame
        if (!isInAir)
        {
            // update running time
            scarfyData.runningTime += dT;
            // update running time for each animation frame
            if (scarfyData.runningTime >= scarfyData.updateTime)
            {
                scarfyData.runningTime = 0.0;
                // update animation frame
                scarfyData.rec.x = scarfyData.frame * scarfyData.rec.width;
                scarfyData.frame++;
                if (scarfyData.frame > 5)
                {
                    scarfyData.frame = 0;
                } 
            }
        }

        // update nebula animation frame
        nebData.runningTime += dT;
        // update running time for each nebula aimation frame
        if (nebData.runningTime >= nebData.updateTime) 
        {
            nebData.runningTime = 0.0;
            // update nebula frame
            nebData.rec.x = nebData.frame * nebData.rec.width;
            nebData.frame++;
            if (nebData.frame > 7)
            {
                nebData.frame = 0;
            }
        }

        // update second nebula animation frame
        neb2Data.runningTime += dT;
        if (neb2Data.runningTime >= neb2Data.updateTime) 
        {
            neb2Data.runningTime = 0.0;
            // update nebula frame
            neb2Data.rec.x = neb2Data.frame * neb2Data.rec.width;
            neb2Data.frame++;
            if (neb2Data.frame > 7)
            {
                neb2Data.frame = 0;
            }
        }

        // draw nebula
        DrawTextureRec(nebula, nebData.rec, nebData.pos, WHITE);
        // draw the second nebula
        DrawTextureRec(nebula, neb2Data.rec, neb2Data.pos, RED);

        // draw scarfy
        DrawTextureRec(scarfy, scarfyData.rec, scarfyData.pos, WHITE);


        // stop drawing
        EndDrawing();
    };
    UnloadTexture(scarfy);
    UnloadTexture(nebula);
    CloseWindow();
}
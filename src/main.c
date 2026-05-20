#include "raylib.h"

#define MAX_FRAME_SPEED		15
#define MIN_FRAME_SPEED 	 1

typedef struct {
    Texture2D texture;
    Rectangle frameRec;
    int currentFrame;
    int framesCounter;
    int frameSpeed;
    int totalFrames;
    int cols;
    int rows;
} Animation;

Animation InitAnimation(const char* path, int width, int height, int totalFrames, int cols, int frameSpeed) {
    Animation anim = { 0 };
    Texture2D tempTex = LoadTexture(path);
    Image img = LoadImageFromTexture(tempTex);
    UnloadTexture(tempTex);
    ImageResizeNN(&img, width, height);
    anim.texture = LoadTextureFromImage(img);
    UnloadImage(img);
    SetTextureFilter(anim.texture, TEXTURE_FILTER_POINT);
    anim.currentFrame = 0;
    anim.framesCounter = 0;
    anim.totalFrames = totalFrames;
    
    // Safeguards to prevent division by zero
    anim.cols = (cols > 0) ? cols : totalFrames;
    anim.rows = (totalFrames + anim.cols - 1) / anim.cols;
    if (anim.rows == 0) anim.rows = 1;
    anim.frameSpeed = (frameSpeed > 0) ? frameSpeed : 1;

    anim.frameRec = (Rectangle){
        0.0f, 
        0.0f, 
        anim.texture.width / anim.cols, 
        anim.texture.height / anim.rows 
    };
    return anim;
}

void UpdateAnimation(Animation* anim) {
    anim->framesCounter++;
    if (anim->framesCounter >= (60 / anim->frameSpeed)) {
        anim->framesCounter = 0;
        anim->currentFrame++;
        if (anim->currentFrame >= anim->totalFrames) anim->currentFrame = 0;
        
        int col = anim->currentFrame % anim->cols;
        int row = anim->currentFrame / anim->cols;
        anim->frameRec.x = (float)col * anim->frameRec.width;
        anim->frameRec.y = (float)row * anim->frameRec.height;
    }
}

void DrawAnimation(Animation anim, Vector2 position, bool flipH) {
    Rectangle source = anim.frameRec;
    if (flipH) {
        source.x += source.width;
        source.width = -source.width;
    }
    DrawTextureRec(anim.texture, source, position, WHITE);
}

void DrawAnimationDebug(Animation anim, Vector2 position) {
    DrawTexture(anim.texture, 0, 0, WHITE);
    DrawRectangleLines((int)anim.frameRec.x, (int)anim.frameRec.y, (int)anim.frameRec.width, (int)anim.frameRec.height, RED);
}

void UnloadAnimation(Animation* anim) {
    UnloadTexture(anim->texture);
}

int main() {
    const int screenWidth = 800;
    const int screenHeight = 450;
    InitWindow(screenWidth, screenHeight, "Raylib - Smooth Kitty Physics");

    // 6 total frames, 3 columns per row, speed 8
    Animation idleCat = InitAnimation("resources/idle_spritesheet.png", 480, 80, 3, 3, 8);
    Animation runCat = InitAnimation("resources/run_spritesheet.png", 480, 80, 3, 3, 8);

    Vector2 catPos = { 100.0f, 100.0f };
    float catSpeed = 250.0f;
    float gravity = 1500.0f;
    float velocityY = 0.0f;
    int isWalking = 0;
    int direction = 1;
    int isGrounded = 0;
    Rectangle groundRect = { 0.0f, 420.0f, 800.0f, 100.0f };

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        if (IsKeyDown(KEY_A) && IsKeyDown(KEY_D)) {
            isWalking = 0;
        } else if (IsKeyDown(KEY_A)) {
            catPos.x -= catSpeed * GetFrameTime();
            isWalking = 1;
            direction = -1;
        } else if (IsKeyDown(KEY_D)) {
            catPos.x += catSpeed * GetFrameTime();
            isWalking = 1;
            direction = 1;
        } else {
            isWalking = 0;
        }
        
        if (IsKeyPressed(KEY_W) && isGrounded) {
            velocityY = -500.0f;
            isGrounded = 0;
        }

        velocityY += gravity * GetFrameTime();
        catPos.y += velocityY * GetFrameTime();

        Rectangle catRect = { catPos.x, catPos.y, idleCat.frameRec.width, idleCat.frameRec.height };

        if (CheckCollisionRecs(catRect, groundRect)) {
            catPos.y = groundRect.y - idleCat.frameRec.height;
            velocityY = 0.0f;
            isGrounded = 1;
        } else {
            isGrounded = 0;
        }

        UpdateAnimation(&idleCat);
        UpdateAnimation(&runCat);
        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawRectangleRec(groundRect, LIME);
	    if (!isGrounded && velocityY < 0) {
		    DrawAnimation(idleCat, catPos, direction == -1);
	    }
	    if (isWalking == 1) {
        	    DrawAnimation(runCat, catPos, direction == -1);
	    } else {
		    DrawAnimation(idleCat, catPos, direction == -1);
	    }
        EndDrawing();
    }

    UnloadAnimation(&idleCat);
    UnloadAnimation(&runCat);
    CloseWindow();

    return 0;
}

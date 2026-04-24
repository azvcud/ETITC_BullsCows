#include <stdio.h>
#include <raylib.h>
#include "BullsCows_Strategy/Bitfield_BullsCows_Strategy.h"
#include "BullsCows_Strategy/Bucket_BullsCows_Strategy.h"
#include "BullsCows_Strategy/Graph_Matching_BullsCows_Strategy.h"
#include "BullsCows_Strategy/Recursive_BullsCows_Strategy.h"

int main(void) {
    int secret[] = {7, 7, 8, 8, 3, 5, 7};
    int guess[] = {8, 7, 8, 7, 7, 5, 9};
    int size = 7;

    //int bucket[10] = {0};

    //int bulls = bitfield_count_bulls(guess, secret, size);
    //int cows = bitfield_count_cows(guess, secret, size);

    //int bulls = bucket_count_bulls(guess, secret, size);
    //int cows = bucket_count_cows(guess, secret, size);

    int bulls = graph_matching_count_bulls(guess, secret, size);
    int cows = graph_matching_count_cows(guess, secret, size);

    //int bulls = recursive_count_bulls(guess, secret, size);
    //int cows = recursive_count_cows(guess, secret, size, bucket);

    const int screen_width = 800;
    const int screen_height = 600;

    InitWindow(screen_width, screen_height, "Raylib [core] example - basic window");
    SetTargetFPS(75);

    while(!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(BLACK);

            float font_size = 20.0;
            float text_spacing = 5.0;

            const char *welcome_text = "Congrats! You created your first window!";
            Vector2 welcome_text_size = MeasureTextEx(GetFontDefault(), welcome_text, font_size, text_spacing);
            float X_centered_wt = ((float)screen_width - welcome_text_size.x) / 2;
            float Y_centered_wt = ((float)screen_height - welcome_text_size.y) / 2;

            DrawTextEx(GetFontDefault(), welcome_text, (Vector2){X_centered_wt, Y_centered_wt}, font_size, text_spacing, LIGHTGRAY);

            char bulls_text[12];
            char cows_text[12];

            snprintf(bulls_text, sizeof(bulls_text), "Bulls: %d", bulls);
            snprintf(cows_text, sizeof(bulls_text), "Cows: %d", cows);

            Vector2 bulls_text_size = MeasureTextEx(GetFontDefault(), bulls_text, font_size, text_spacing);
            Vector2 cows_text_size = MeasureTextEx(GetFontDefault(), cows_text, font_size, text_spacing);

            float X_centered_bt = ((float)screen_width - bulls_text_size.x) / 2;
            float Y_centered_bt = ((float)screen_height - bulls_text_size.y) / 2;

            float X_centered_ct = ((float)screen_width - cows_text_size.x) / 2;
            float Y_centered_ct = ((float)screen_height - cows_text_size.y) / 2;

            DrawTextEx(GetFontDefault(), bulls_text, (Vector2){X_centered_bt, Y_centered_bt + 30}, font_size, text_spacing, LIGHTGRAY);
            DrawTextEx(GetFontDefault(), cows_text, (Vector2){X_centered_ct, Y_centered_ct + 60}, font_size, text_spacing, LIGHTGRAY);

            DrawLine(screen_width / 2, 0, screen_width / 2, 600, GREEN);
            DrawLine(0, screen_height / 2, 800, screen_height / 2, RED);
        EndDrawing();        
    }

    CloseWindow();

    return 0;
}

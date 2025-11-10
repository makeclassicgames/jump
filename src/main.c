/*
Ejemplo de una mecánica de salto simple utilizando raylib y raygui.
Permite ajustar la gravedad y la fuerza de salto mediante sliders en la interfaz gráfica.
Realizado por Make Classic Games (https://makeclassicgames.dev)
*/
#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "../src/raygui.h" //Módulo de Raygui; recuerda establecer la ruta correcta si es necesario

int main(void)
{
    InitWindow(800, 450, "Mecanica del Salto - Raylib + Raygui");
    SetTargetFPS(60);

    float playerY = 300; // Posición vertical inicial del jugador
    float velocity = 0; //velocidad vertical
    bool isOnGround = true; // Indica si el jugador está en el suelo

    float gravity = 500.0f; //Gravedad
    float jumpForce = 300.0f; //Fuerza de salto

    Rectangle player = {400, playerY, 50, 50};

    while (!WindowShouldClose())
    {
        float delta = GetFrameTime();

        // Controles GUI
        GuiSlider((Rectangle){40, 20, 200, 20}, "Gravedad", NULL, &gravity, 100, 1000);
        GuiSlider((Rectangle){40, 50, 200, 20}, "Fuerza Salto", NULL, &jumpForce, 100, 600);

        // Lógica del salto
        if (IsKeyPressed(KEY_SPACE) && isOnGround)
        {
            velocity = -jumpForce; //establece la velocidad de salto
            isOnGround = false;
        }

        // Física
        velocity += gravity * delta; //calcula la nueva velocidad con la gravedad
        player.y += velocity * delta; //actualiza la posición del jugador

        // Colisión con el suelo
        if (player.y + player.height >= 400)
        {
            player.y = 400 - player.height;
            velocity = 0;
            isOnGround = true;
        }

        // Dibujado
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawRectangleRec(player, BLUE);
        DrawLine(0, 400, 800, 400, DARKGRAY);

        GuiLabel((Rectangle){240, 20, 200, 20}, TextFormat("Gravedad: %.0f", gravity));
        GuiLabel((Rectangle){240, 50, 200, 20}, TextFormat("Fuerza Salto: %.0f", jumpForce));

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
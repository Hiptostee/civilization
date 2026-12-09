#include "raylib.h"
#include "simulation/include/simulation.hpp"

int main() {
  // Initialize window and OpenGL context
  InitWindow(800, 60, "raylib in C++");
  SetTargetFPS(60);
  int monitor = GetCurrentMonitor();
  SetWindowSize(GetMonitorWidth(monitor), GetMonitorHeight(monitor));
  ToggleFullscreen();

  int cell_size_x = GetScreenWidth() / width;
  int cell_size_y = GetScreenHeight() / height;

  init();
  int hour = 0;
  int selected_id = -1;
  while (!WindowShouldClose()) {
    if (IsKeyPressed(KEY_SPACE)) {
      tick(hour++);
    }
    BeginDrawing();
      for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
          int pox = x * cell_size_x;
          int poy = y * cell_size_y;

          if (world[y][x].biome == Biome::RIVER) {
            DrawRectangle(pox, poy, cell_size_x, cell_size_y, SKYBLUE);
          }
          if (world[y][x].biome == Biome::MOUNTAINS) {
            DrawRectangle(pox, poy, cell_size_x, cell_size_y, LIGHTGRAY);
          }
          if (world[y][x].biome == Biome::DESERT) {
            DrawRectangle(pox, poy, cell_size_x, cell_size_y, YELLOW);
          }
          if (world[y][x].biome == Biome::FOREST) {
            DrawRectangle(pox, poy, cell_size_x, cell_size_y, GREEN);
          }
          if (world[y][x].biome == Biome::PLAINS) {
            DrawRectangle(pox, poy, cell_size_x, cell_size_y, LIME);
          }
          DrawRectangleLines(pox, poy, cell_size_x, cell_size_y, DARKBLUE);
        }
      }
      std::vector<std::vector<size_t>> occupants(width * height);
      for (Character& c : characters) { 
        if (!c.biological_state.alive) continue;
        occupants[c.external_state.location].push_back(c.id);
      }
      for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
          int id = (y * width + x);
          int count = occupants[id].size();
          if (count == 0) continue;
          
          int columns = std::ceil(std::sqrt(count));
          int rows = (count + columns - 1) / columns;

          float spacing_x = (float)cell_size_x / columns;
          float spacing_y = (float)cell_size_y / rows;         
          for (int i = 0; i < count; i++) {
            int local_x = i % columns;
            int local_y = i / columns;
            int center_x = x * cell_size_x
                         + local_x * spacing_x
                         + spacing_x / 2;
            int center_y = y * cell_size_y
                         + local_y * spacing_y
                         + spacing_y / 2;
            DrawCircle(center_x, center_y, 8, BLACK);
            Color color = occupants[id][i] == selected_id ? RED : BLACK;
            DrawCircle(center_x, center_y, 8, color);
            Vector2 center = {
                static_cast<float>(center_x),
                static_cast<float>(center_y)
            };

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
                CheckCollisionPointCircle(GetMousePosition(), center, 8)) {
                selected_id = occupants[id][i];
            }
          }
        }
      }
    DrawText(TextFormat("Hour: %d", hour), 10, 10, 24, WHITE);
    if (selected_id != -1) {
        for (const Character& c : characters) {
            if (c.id != selected_id) continue;
            DrawRectangle(20, 50, 300, 220, BLACK);
            DrawText(TextFormat("Character: %zu", c.id),
                     30, 60, 20, WHITE);
            DrawText(TextFormat("Health: %.1f", c.biological_state.health),
                     30, 100, 20, WHITE);
            DrawText(TextFormat("Hunger: %.1f", c.biological_state.hunger),
                     30, 130, 20, WHITE);
            DrawText(TextFormat("Thirst: %.1f", c.biological_state.thirst),
                     30, 160, 20, WHITE);
            DrawText(TextFormat("Energy: %.1f", c.biological_state.energy),
                     30, 190, 20, WHITE);
            break;
        }
    }
    EndDrawing();
  }

  // De-initialization
  CloseWindow();
  return 0;
}

#include "include/world.h"
#include <random>

World generateWorld(size_t width, size_t height) {
  std::vector<std::vector<Location>> world(height, std::vector<Location>(width));
  extern std::mt19937 gen;
  std::uniform_int_distribution<> loc(0, static_cast<int>(Biome::COUNT - 1));

  for (size_t i = 0; i < height; i++) {
    for (size_t j = 0; j < width; j++) {
      Biome biome = (Biome) loc(gen);
      size_t id = (i * width) + j;
      struct Location location = {.id = id, .biome = biome};
      world[i][j] = location; 
    }  
  }

  return world;
}

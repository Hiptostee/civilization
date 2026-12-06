#pragma once

#include <unordered_map>
#include <vector>

enum Biome {
  FOREST,
  DESERT,
  MOUNTAINS,
  PLAINS,
  RIVER,
  COUNT,
};

struct BiomeProperties {
  double temperature;
  double humidity;
  double terrain_difficulty;
  double food_abundance;
  double water_abundance;
};

const std::array<BiomeProperties, static_cast<size_t>(Biome::COUNT)> biome_properties = {{
    {18, 0.75, 0.4, 0.8, 0.6},
    {35, 0.10, 0.3, 0.1, 0.05},
    {5,  0.40, 0.9, 0.3, 0.5},
    {22, 0.50, 0.1, 0.5, 0.3},
    {20, 0.80, 0.2, 0.7, 1.0}
}};

struct Location {
  size_t id;
  Biome biome;
  // std::vector<size_t> neighbors;
};





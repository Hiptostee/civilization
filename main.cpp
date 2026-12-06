#include "characters/include/generateCharacter.h"
#include "characters/include/character.h"
#include "world/include/world.h"
#include <algorithm>

const size_t height = 20;
const size_t width = 10;
const size_t num_actors = 10;
const size_t total_time = 72;

std::vector<Character> characters;
World world;

void init() {
  world = generateWorld(width, height);

  characters.reserve(num_actors);

  for (int i = 0; i < num_actors; i++) {
    struct Character character = generateCharacter(width, height);
    characters.push_back(character);
  } 
}

void tick(int hour) {
  for (Character &character : characters) {
    if (!character.biological_state.alive) continue;

    size_t id = character.external_state.location;
    size_t x = id % width;
    size_t y = id / width;
    Biome biome = world[y][x].biome;
    const BiomeProperties &properties = biome_properties[static_cast<size_t>(biome)];

    double mean = character.intrinsic_attributes.gender ? 154.0 : 132.0;
    double sd = character.intrinsic_attributes.gender ? 26.5 : 22.0;

    double weight_z_score = (character.intrinsic_attributes.weight - mean) / sd;

    character.biological_state.hunger += 2.0 * (1 + 0.15 * (weight_z_score));
    character.biological_state.thirst += 3.0 * (1 + 0.025 * std::max(0.0, properties.temperature - 20.0)
      + 0.3*(1 - properties.humidity));
    character.biological_state.energy -= 3.0 * (1 + 0.5 * (0.45 - character.intrinsic_attributes.endurance));

    if (character.biological_state.hunger > 70) character.biological_state.health -= 1.0;
    if (character.biological_state.thirst > 70) character.biological_state.health -= 1.0;
    if (character.biological_state.energy < 30) {
      character.biological_state.stress += 1.0;
      if (character.biological_state.energy < 10) {
        character.biological_state.health -= 1.0;
      }
    }

    character.biological_state.hunger = std::clamp(character.biological_state.hunger, 0.0, 100.0);
    character.biological_state.health = std::clamp(character.biological_state.health, 0.0, 100.0);
    character.biological_state.thirst = std::clamp(character.biological_state.thirst, 0.0, 100.0);
    character.biological_state.energy = std::clamp(character.biological_state.energy, 0.0, 100.0);
    if ((hour + 1) % 8760 == 0) character.intrinsic_attributes.age++;

    if (character.biological_state.health <= 0.0) {
      character.biological_state.alive = false;
    }

  }
}

int main() {
  init();
  for (int i = 0; i < total_time; i++) {
    tick(i);
  }
}

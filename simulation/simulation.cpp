#include "include/simulation.hpp"
#include "../characters/include/character.h"
#include "../characters/include/generateCharacter.h"
#include <random>

std::vector<Character> characters;
World world;

extern std::mt19937 gen;

void init() {
  world = generateWorld(width, height);

  characters.reserve(num_actors);

  for (int i = 0; i < num_actors; i++) {
    struct Character character = generateCharacter(width, height);
    characters.push_back(character);
  } 
}

void validateBiologicalState(Character& character) {
  
    character.biological_state.hunger = std::clamp(character.biological_state.hunger, 0.0, 100.0);
    character.biological_state.health = std::clamp(character.biological_state.health, 0.0, 100.0);
    character.biological_state.thirst = std::clamp(character.biological_state.thirst, 0.0, 100.0);
    character.biological_state.energy = std::clamp(character.biological_state.energy, 0.0, 100.0);
    character.biological_state.stress = std::clamp(character.biological_state.stress, 0.0, 100.0);

    if (character.biological_state.health <= 0.0) {
      character.biological_state.alive = false;
    }
}

void updateBiologicalState(Character& character, int hour) {
    if (!character.biological_state.alive) return;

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

    if ((hour + 1) % 8760 == 0) character.intrinsic_attributes.age++;
    
    validateBiologicalState(character);
}

Actions randomAction() {
  std::uniform_int_distribution<> action(0, static_cast<int>(Actions::ACTIONS_COUNT - 1));
  return (Actions)action(gen);
}

Actions instinctualActions(Character& character) {
    Biome biome = static_cast<Biome>(
        character.external_state.location
    );

    const auto& properties = biome_properties[biome];
    auto& state = character.biological_state;
    auto& inventory = character.external_state.inventory;

    double openness =
        character.intrinsic_attributes.personality.openness;

    if (state.hunger > 50) {
        if (inventory[Item::FOOD] > 0)
            return Actions::EAT;

        double p = (openness + 1.0 - properties.food_abundance) / 2.0;

        return std::bernoulli_distribution(p)(gen)
            ? Actions::TRAVEL
            : Actions::FORAGE;
    }

    if (state.thirst > 50) {
        if (inventory[Item::WATER] > 0)
            return Actions::DRINK;

        double p = (openness + 1.0 - properties.water_abundance) / 2.0;

        return std::bernoulli_distribution(p)(gen)
            ? Actions::TRAVEL
            : Actions::COLLECT_WATER;
    }

    if (state.energy < 50 || state.stress > 50)
        return Actions::SLEEP;

    return Actions::IDLE;
}


Actions selectAction(Character& character) {
  return randomAction(); 
}

void performAction(Character& character, Actions action) {
  if (!character.biological_state.alive) return;

  character.external_state.current_action = action;

  if (action == Actions::EAT &&
    character.external_state.inventory[Item::FOOD] == 0) {
    return;
  }
  if (action == Actions::DRINK &&
    character.external_state.inventory[Item::WATER] == 0) {
    return;
  }
  if (action == Actions::TRAVEL) {
      std::uniform_int_distribution<int> offset(-1, 1);
      size_t id = character.external_state.location;
      int x = id % width;
      int y = id / width;
      int new_x = x + offset(gen);
      int new_y = y + offset(gen);

      if (new_x >= 0 && new_x < static_cast<int>(width) &&
          new_y >= 0 && new_y < static_cast<int>(height)) {
          character.external_state.location = new_y * width + new_x;
      }
  }

  ActionProperties properties = action_properties.at(action);  

  size_t id = character.external_state.location;
  size_t x = id % width;
  size_t y = id / width;
  Biome biome = world[y][x].biome;
  const BiomeProperties& biome_props =
      biome_properties[static_cast<size_t>(biome)];

  if (action == Actions::FORAGE) {
    double lost_probability = properties.outcomes[0].probability * (1.0 - biome_props.food_abundance);
    properties.outcomes[0].probability -= lost_probability;
    properties.outcomes[1].probability += lost_probability;

  }

  if (action == Actions::COLLECT_WATER) {
    double lost_probability = properties.outcomes[0].probability * (1.0 - biome_props.water_abundance);
    properties.outcomes[0].probability -= lost_probability;
    properties.outcomes[1].probability += lost_probability;

  }

  std::uniform_real_distribution<> rand(0, 1);
  double num = rand(gen);
  double cumulative = 0.0;
  for (ActionOutcome& property : properties.outcomes) {
    cumulative += property.probability;
    if (cumulative > num) {
      character.biological_state.hunger += property.hunger_delta;
      character.biological_state.thirst += property.thirst_delta;
      character.biological_state.stress += property.stress_delta;
      character.biological_state.energy += property.energy_delta;
      character.biological_state.health += property.health_delta;

      character.external_state.inventory[Item::FOOD] += property.food_delta;
      character.external_state.inventory[Item::WATER] += property.water_delta;

      validateBiologicalState(character);
      break;
    }
  }
}

void tick(int hour) {
  for (Character &character : characters) {
    if (!character.biological_state.alive) continue;
    updateBiologicalState(character, hour);
    Actions action = instinctualActions(character);
    performAction(character, action);
  }
}


#pragma once

#include "../../world/include/world.h"
#include "../../characters/include/character.h"

extern std::vector<Character> characters;
extern World world;
inline constexpr size_t width = 10;
inline constexpr size_t height = 20;
inline constexpr size_t num_actors = 100;
inline constexpr size_t total_time = 500;


void init();
void validateBiologicalState(Character& character);
void updateBiologicalState(Character& character, int hour);
void performAction(Character& character, Actions action);
Actions selectAction(Character& character);
void tick(int hour);

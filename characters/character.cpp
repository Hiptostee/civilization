#include "include/types.h"
#include <random>
#include "include/generatePersonality.h"
#include "include/character.h"
#include "include/generateCharacter.h"
#include "../world/include/locations.h"

std::random_device rd;
std::mt19937 gen{rd()};

std::uniform_int_distribution<> gend(0, 1);

static int next_id = 0;

int calculateHeight(int gender) {
  if (gender) {
    std::normal_distribution<double> male(69, 3);
    return male(gen);
  } else {
    std::normal_distribution<double> female(63.5, 2.7);
    return female(gen);
  }
}

int calculateWeight(int gender) {
  if (gender) {
    std::normal_distribution<double> male(154, 26.5);
    return male(gen);
  } else {
    std::normal_distribution<double> female(132, 22);
    return female(gen);
  }
}

int calculateIq() {
  std::normal_distribution<double> iq(100, 15);
  return static_cast<int>(iq(gen));
}

double calculateStrength(int gender) {
  if (gender) {
    std::normal_distribution<double> male(0.35, 0.08);
    return male(gen);
  } else {
    std::normal_distribution<double> female(0.22, 0.06);
    return female(gen);
  }
}

double calculateEndurance(int gender) {
  if (gender) {
    std::normal_distribution<double> male(0.45, 0.10);
    return male(gen);
  } else {
    std::normal_distribution<double> female(0.45, 0.1);
    return female(gen);
  }
}

struct Character generateCharacter(size_t x, size_t y) {
  int age = 18;
  int gender = gend(gen); 
  double height = calculateHeight(gender);
  double weight = calculateWeight(gender);
  int iq = calculateIq();
  double strength = calculateStrength(gender);
  double endurance = calculateEndurance(gender);
  struct Personality personality = generatePersonality();

  struct IntrinsicAttributes intrinsic_attributes = {
    .age = age,
    .gender = gender,
    .personality = personality,
    .height = height,
    .weight = weight,
    .strength = strength,
    .endurance = endurance,
    .iq = iq,
  };

  std::uniform_int_distribution<> locx(0, x);
  std::uniform_int_distribution<> locy(0, y);
  int x_location = locx(gen);
  int y_location = locy(gen);
  int action = Actions::IDLE;
  bool has_shelter = false;

  struct ExternalState external_state = {
    .location = static_cast<int>(x_location * x + y_location),
    .current_action = action,
    .has_shelter = has_shelter,
  };

  double health = 100;
  double hunger = 0;
  double thirst = 0;
  bool alive = true;
  double energy = 100;
  double reproductive_drive = 50;
  double stress = 0;

  struct BiologicalState biological_state = {
    .health = health,
    .hunger = hunger,
    .thirst = thirst,
    .energy = energy,
    .stress = stress,
    .reproductive_drive = reproductive_drive,
    .alive = alive,
  };

  struct Character character = {
    .id = next_id++,
    .intrinsic_attributes = intrinsic_attributes,
    .biological_state = biological_state,
    .external_state = external_state,
  };

  return character; 
}

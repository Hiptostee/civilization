#ifndef TYPES_H
#define TYPES_H

#include <array>
#include "item.h"
#include "actions.h"

struct Personality {
  double openness = 0.0;
  double conscientiousness = 0.0;
  double extraversion = 0.0;
  double agreeableness = 0.0;
  double neuroticism = 0.0;
};

struct IntrinsicAttributes {
  int age;
  int gender;
  struct Personality personality;
  double height; //inches
  double weight; //lbs
  double strength;
  double endurance;
  int iq;
};

struct BiologicalState {
  double health;
  double hunger;
  double thirst;
  double energy;
  double stress;
  double reproductive_drive;
  bool alive;
};

struct ExternalState {
  int location;
  int current_action;
  bool has_shelter;
  std::array<int, ITEM_COUNT> inventory; 
};

#endif

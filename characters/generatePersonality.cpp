#include <random>
#include "include/types.h"
#include "include/generatePersonality.h"

extern std::mt19937 gen;
std::normal_distribution d{0.5, 0.1};

struct Personality generatePersonality() {
  struct Personality personality = {
    .openness = d(gen),
    .conscientiousness = d(gen),
    .extraversion = d(gen),
    .agreeableness = d(gen),
    .neuroticism = d(gen),
  };

  return personality;
}


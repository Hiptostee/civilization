#pragma once

#include <vector>

enum Actions {
  FORAGE,
  COLLECT_WATER,
  EAT,
  DRINK,
  SLEEP,
  TRAVEL,
  IDLE,
  ACTIONS_COUNT,
};

struct ActionOutcome {
  double probability;

  double hunger_delta;
  double health_delta;
  double thirst_delta;
  double energy_delta;
  double stress_delta;

  int food_delta;
  int water_delta;
};

struct ActionProperties {
  std::vector<ActionOutcome> outcomes;
};

const std::array<ActionProperties, Actions::ACTIONS_COUNT> action_properties = {{
    // FORAGE
    {{
        {.probability = 0.64, .energy_delta = -5, .food_delta = 1},
        {.probability = 0.35, .energy_delta = -5},
        {.probability = 0.01, .energy_delta = -5, .health_delta = -10}
    }},

    // COLLECT_WATER
    {{
        {.probability = 0.80, .energy_delta = -3, .water_delta = 1},
        {.probability = 0.20, .energy_delta = -3}
    }},

    // EAT
    {{
        {.probability = 1.0, .hunger_delta = -30, .food_delta = -1}
    }},

    // DRINK
    {{
        {.probability = 1.0, .thirst_delta = -40, .water_delta = -1}
    }},

    // SLEEP
    {{
        {.probability = 1.0, .energy_delta = 15, .stress_delta = -5}
    }},

    // IDLE
    {{
        {.probability = 1.0}
    }}
}};

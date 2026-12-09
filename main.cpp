#include "simulation/include/simulation.hpp"

int main() {
  init();
  for (int i = 0; i < total_time; i++) {
    tick(i);
  }
}

#ifndef CHARACTER_H
#define CHARACTER_H

#include "types.h"

struct Character {
  int id;
  struct IntrinsicAttributes intrinsic_attributes;
  struct BiologicalState biological_state;
  struct ExternalState external_state;
};

#endif

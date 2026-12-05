#include <Arduino.h>
#include "app/PetApplication.h"
namespace { pet::PetApplication app; }
void setup() { app.begin(); }
void loop() { app.tick(); yield(); }

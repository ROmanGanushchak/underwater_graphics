#include "particle.h"


void Particle::update(f32 dt) {
    remaining_lifetime -= dt;
}
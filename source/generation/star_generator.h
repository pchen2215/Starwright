#ifndef STAR_GENERATOR_H
#define STAR_GENERATOR_H

#include "body_generator.h";

class Star;
class StarGenerator {
public:
    Star* generate() const;
};

#endif

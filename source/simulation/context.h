#ifndef CONTEXT_H
#define CONTEXT_H

#include "../utils/time.h"

class Context {
public:
    virtual void step() = 0;
    virtual void sleep(const Time& t) = 0;
    virtual void unsleep(const Time& t) = 0;
};

#endif

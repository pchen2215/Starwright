#ifndef SYSTEM_GENERATOR_H
#define SYSTEM_GENERATOR_H

class System;
class SystemObject;

class SystemGenerator {
public:
    /**
     * @brief Generates a system according to generator configuration.
     * @returns A pointer to the new system.
     */
    System* generate() const;
private:

};

#endif

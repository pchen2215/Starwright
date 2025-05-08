#ifndef SYSTEM_H
#define SYSTEM_H

#include "component/component.h"
#include <bitset>

class System {
public:
    /**
     * @brief Runs the System on the database.
     **/
    virtual void run() = 0;

protected:
    /**
     * @brief Default constructor.
     **/
    System();

    /**
     * @brief Value constructor.
     **/
    System(const std::bitset<NUM_COMPONENTS>& required_components);
private:

};



#endif

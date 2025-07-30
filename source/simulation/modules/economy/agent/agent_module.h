#ifndef __AGENT_MODULE_H
#define __AGENT_MODULE_H

// Same-directory headers
#include "include.h"

// Other-directory headers
#include "common/data_structures/index_map.h"

class AgentModule {
public:
private:
    ds::index_map<agentID, int> _agents;
};

#endif

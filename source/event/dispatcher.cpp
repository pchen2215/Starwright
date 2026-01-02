#include "dispatcher.h"

void ev::Dispatcher::process(const SDL_Event& e) {
    for (const vfunc_t& func: _vsubs[e.type]) { func(); }
    for (const efunc_t& func: _esubs[e.type]) { func(e); }
}

void ev::Dispatcher::subscribe(uint32 type, vfunc_t func) {
    _vsubs[type].push_back(std::move(func));
}

void ev::Dispatcher::subscribe(uint32 type, efunc_t func) {
    _esubs[type].push_back(std::move(func));
}

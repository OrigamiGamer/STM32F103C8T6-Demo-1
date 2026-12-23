#ifndef CHAOS_SYSTEM_H
#define CHAOS_SYSTEM_H

#include <cstdint>

namespace chaos::core {

    class System {
    public:
        static uint32_t getCurrentTime();
    };

} // namespace chaos::core

#endif
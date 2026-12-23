#ifndef CHAOS_ENGINE_H
#define CHAOS_ENGINE_H

#include <stdint.h>

namespace chaos::core {

    class Engine {
    private:
        bool _terminated = false;

        uint32_t _currentTime = 0;
        uint32_t _deltaTime = 0;

    public:
        Engine();

        ~Engine() = default;

        void start();

        void terminate();
    };

} // namespace chaos::core

#endif // CHAOS_ENGINE_H
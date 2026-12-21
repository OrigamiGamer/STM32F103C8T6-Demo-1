#include "Core/Engine.h"

namespace chaos::core {

    Engine::Engine()
    {
    }

    void Engine::start()
    {
        // engine loop
        while (!_terminated)
        {
        }
    }

    void Engine::terminate()
    {
        _terminated = true;
    }

} // namespace chaos::core
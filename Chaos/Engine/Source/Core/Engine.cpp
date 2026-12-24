#include "Core/Engine.h"

#include "Core/System.h"

#include <cstdint>

namespace chaos::core {

    Engine::Engine()
    {
    }

    void Engine::start()
    {
        _currentTime = System::getCurrentTime();
        uint32_t lastTime = _currentTime;
        // engine loop
        while (!_terminated)
        {
            
            _currentTime = System::getCurrentTime();
            _deltaTime = _currentTime - lastTime;
            lastTime = _currentTime;
        }
    }

    void Engine::terminate()
    {
        _terminated = true;
    }

} // namespace chaos::core
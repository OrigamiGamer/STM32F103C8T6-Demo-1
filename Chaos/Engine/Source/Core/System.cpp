#include "Drivers/Include/chrono.h"

#include "Core/System.h"

namespace chaos::core {

    uint32_t System::getCurrentTime()
    {
        return driver::chrono::getTick();
    }

} // namespace chaos::core
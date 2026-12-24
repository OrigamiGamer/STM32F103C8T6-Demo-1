#include "Drivers/Include/chrono.h"

#include "Drivers/drivers.h"

#include <cstdint>

#ifdef CHAOS_DRIVER_STM32
#include "stm32f1xx_hal.h"
#endif

namespace chaos::driver::chrono {

    uint32_t getTick()
    {
#ifdef CHAOS_DRIVER_STM32
        return HAL_GetTick();
#else
        return 0;
#endif
    }

} // namespace chaos::driver::chrono
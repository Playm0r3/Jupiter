//
// Created by Warren on 18/12/2026.
//

#ifndef JUPITER_DEVICE_H
#define JUPITER_DEVICE_H

#include "types.h"

namespace sole
{
    class Device
    {
    public:

        virtual ~Device() = default;

        virtual void createDevice(DeviceParameter* parameter) = 0;
        virtual void destroyDevice() = 0;

    };
}

#endif //JUPITER_DEVICE_H

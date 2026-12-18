//
// Created by Warren on 18/12/2026.
//

#ifndef JUPITER_VULKAN_DEVICE_H
#define JUPITER_VULKAN_DEVICE_H

#include <vulkan/vulkan.h>

#include "sole/device.h"

namespace sole
{
    class VulkanDevice : public Device
    {
    public:

        VulkanDevice();

        void createDevice(DeviceParameter* parameter) override;
        void destroyDevice() override;

    private:

        static VkApplicationInfo getApplicationInfo();

    };
}

#endif //JUPITER_VULKAN_DEVICE_H

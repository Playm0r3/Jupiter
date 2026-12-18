//
// Created by Warren on 18/12/2026.
//

#include "vulkan_device.h"

namespace sole
{
    VulkanDevice::VulkanDevice()
    {
        // nothing to do here
    }

    void VulkanDevice::createDevice(DeviceParameter* parameter)
    {

    }

    void VulkanDevice::destroyDevice()
    {

    }

    VkApplicationInfo VulkanDevice::getApplicationInfo()
    {
        VkApplicationInfo info{};

        info.pApplicationName = "Jupiter Program";
        info.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
        info.pEngineName = "Sole engine";
        info.engineVersion = VK_MAKE_VERSION(1, 0, 0);
        info.apiVersion = VK_API_VERSION_1_4;

        return info;
    }
}

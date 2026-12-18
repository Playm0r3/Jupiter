find_package(Vulkan REQUIRED)

add_library(SOLE_VULKAN STATIC
    vulkan_device.cpp
)

target_link_libraries(SOLE_VULKAN
    PUBLIC SOLE_CORE
    PRIVATE Vulkan::Vulkan
)

target_compile_definitions(SOLE_VULKAN PUBLIC RHI_BACKEND_VULKAN=1)

if(WIN32)
    set(SOLE_DEFAULT_BACKEND "D3D12")
else()
    set(SOLE_DEFAULT_BACKEND "Vulkan")
endif()

set(SOLE_BACKEND "D3D12" CACHE STRING "Backend graphique (D3D12 ou Vulkan)")
set_property(CACHE SOLE_BACKEND PROPERTY STRINGS D3D12 Vulkan)

if(SOLE_BACKEND STREQUAL "D3D12" AND NOT WIN32)
    message(FATAL_ERROR "D3D12 est disponible que pour Windows")
endif()

add_subdirectory(sources/core)

if(SOLE_BACKEND STREQUAL "D3D12")
    add_subdirectory(backends/d3d12)
    set(SOLE_BACKEND_TARGET SOLE_D3D12)
elseif(SOLE_BACKEND STREQUAL "Vulkan")
    add_subdirectory(backends/vulkan)
    set(SOLE_BACKEND_TARGET SOLE_D3D12)
else()
    message(FATAL_ERROR "SOLE_BACKEND invalid value : ${SOLE_BACKEND}")
endif()

add_library(SOLE INTERFACE)
target_link_libraries(SOLE INTERFACE SOLE_CORE ${SOLE_BACKEND_TARGET})
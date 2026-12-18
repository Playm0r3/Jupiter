add_library(SOLE_D3D12 STATIC
    directx_device.cpp
)

target_link_libraries(SOLE_D3D12
        PUBLIC SOLE_CORE
        PRIVATE d3d12 dxgi dxguid
)

target_compile_definitions(SOLE_D3D12 PUBLIC SOLE_BACKEND_D3D12=1)
//
// Created by Warren on 18/12/2026.
//

#include <wrl.h>
#include <d3d12.h>
#include <dxgi1_6.h>

#include "directx_device.h"
#include "helper.h"

namespace sole
{

    DirectXDevice::DirectXDevice()
    {
        // Empty constructor nothing to do here
    }

    void DirectXDevice::createDevice(DeviceParameter* parameter)
    {
        ComPtr<IDXGIAdapter4> adapter = getAdapter(parameter->useWarp);
        ThrowIfFailed(D3D12CreateDevice(adapter.Get(), D3D_FEATURE_LEVEL_12_2, IID_PPV_ARGS(&device)));
        enableDebugMessages(); // if compilation is on debug mode
    }

    void DirectXDevice::destroyDevice()
    {

    }

    ComPtr<IDXGIAdapter4> DirectXDevice::getAdapter(bool useWarp)
    {
        ComPtr<IDXGIFactory4> factory;
        UINT flags = 0;

#ifdef _DEBUG
        flags = DXGI_CREATE_FACTORY_DEBUG;
#endif

        ThrowIfFailed(CreateDXGIFactory2(flags, IID_PPV_ARGS(&factory)));

        ComPtr<IDXGIAdapter1> adapter;
        ComPtr<IDXGIAdapter4> adapter4;

        if (useWarp)
        {
            ThrowIfFailed(factory->EnumWarpAdapter(IID_PPV_ARGS(&adapter)));
            ThrowIfFailed(adapter.As(&adapter4));

            return adapter4;
        }

        SIZE_T maxDedicatedVideoMemory = 0;
        for (UINT i = 0; factory->EnumAdapters1(i, &adapter) != DXGI_ERROR_NOT_FOUND; ++i)
        {
            DXGI_ADAPTER_DESC1 desc;
            adapter->GetDesc1(&desc);

            if ((desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) == 0 &&
                SUCCEEDED(D3D12CreateDevice(adapter.Get(), D3D_FEATURE_LEVEL_12_2, __uuidof(ID3D12Device), nullptr)) &&
                desc.DedicatedVideoMemory > maxDedicatedVideoMemory)
            {
                maxDedicatedVideoMemory = desc.DedicatedVideoMemory;
                ThrowIfFailed(adapter.As(&adapter4));
            }
        }

        return adapter4;
    }

    void DirectXDevice::enableDebugMessages()
    {
#ifdef _DEBUG

        if (SUCCEEDED(device.As(&infoQueue)))
        {
            infoQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_CORRUPTION, TRUE);
            infoQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_ERROR, TRUE);
            infoQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_WARNING, TRUE);

            D3D12_MESSAGE_SEVERITY severities[] = { D3D12_MESSAGE_SEVERITY_INFO };
            D3D12_MESSAGE_ID deniedIds[] = {
                D3D12_MESSAGE_ID_CLEARRENDERTARGETVIEW_MISMATCHINGCLEARVALUE,
                D3D12_MESSAGE_ID_MAP_INVALID_NULLRANGE,
                D3D12_MESSAGE_ID_UNMAP_INVALID_NULLRANGE,
            };

            D3D12_INFO_QUEUE_FILTER newFilter = {};

            newFilter.DenyList.NumSeverities = _countof(severities);
            newFilter.DenyList.pSeverityList = severities;
            newFilter.DenyList.NumIDs = _countof(deniedIds);
            newFilter.DenyList.pIDList = deniedIds;

            ThrowIfFailed(infoQueue->PushStorageFilter(&newFilter));
        }

#endif
    }
}

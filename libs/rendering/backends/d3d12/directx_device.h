//
// Created by Warren on 18/12/2026.
//

#ifndef JUPITER_DIRECTXDEVICE_H
#define JUPITER_DIRECTXDEVICE_H

#include <wrl.h>
#include <d3d12.h>
#include <dxgi1_6.h>

#include "sole/device.h"

using namespace Microsoft::WRL;

namespace sole
{
    class DirectXDevice : public Device
    {
    public:

        DirectXDevice();

        void createDevice(DeviceParameter* parameter) override;
        void destroyDevice() override;

    private:

        ComPtr<ID3D12Device2> device;
        ComPtr<ID3D12InfoQueue> infoQueue;

        static ComPtr<IDXGIAdapter4> getAdapter(bool useWarp);
        void enableDebugMessages();

    };
}

#endif //JUPITER_DIRECTXDEVICE_H

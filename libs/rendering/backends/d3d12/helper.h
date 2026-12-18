//
// Created by Warren on 18/12/2026.
//

#ifndef JUPITER_HELPER_H
#define JUPITER_HELPER_H

#include <exception>
#include <d3d12.h>

namespace sole
{
    inline void ThrowIfFailed(HRESULT hr)
    {
        if (FAILED(hr))
        {
            throw std::exception();
        }
    }
}

#endif //JUPITER_HELPER_H

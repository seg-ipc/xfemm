// SPDX-FileCopyrightText: 2026 SEG-IPC Integrated Generator
// SPDX-License-Identifier: Aladdin
// See /cfemm/LICENSE-FEMM.txt for license text.

#include "CMaterialProp.h"

#include <cstring>
#include <iostream>
#include <new>

int main()
{
    using femm::CMMaterialProp;

    // Zero-filled storage can hide a missing initializer. A positive MuMax
    // would select incremental permeability with an empty slope table.
    alignas(CMMaterialProp) unsigned char storage[sizeof(CMMaterialProp)];
    std::memset(storage, 0x3f, sizeof storage);
    auto *material = new (storage) CMMaterialProp;
    if (material->MuMax != 0.)
    {
        std::cerr << "A new magnetic material must have zero MuMax\n";
        material->~CMMaterialProp();
        return 1;
    }

    double mu1, mu2;
    material->GetMu(0., 0., mu1, mu2);
    material->~CMMaterialProp();
    if (mu1 != 1. || mu2 != 1.)
    {
        std::cerr << "Unexpected relative permeability at zero field\n";
        return 1;
    }

    CMMaterialProp source;
    source.MuMax = 42.;
    auto *copy = new (storage) CMMaterialProp(source);
    const bool copied = copy->MuMax == source.MuMax;
    copy->~CMMaterialProp();
    if (!copied)
    {
        std::cerr << "A magnetic material copy must preserve MuMax\n";
        return 1;
    }
    return 0;
}

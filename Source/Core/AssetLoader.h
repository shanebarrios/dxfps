#pragma once

#include "Lib/String.h"

template <typename T> struct AssetLoader
{
    static bool Load(StringView path, T& asset);

    static void Unload(T& asset);
};

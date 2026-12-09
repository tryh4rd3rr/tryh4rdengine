#pragma once

#include "base.h"

typedef char const* const* (*ExtensionCallback)(u32*);

void vulkan_init(const char* name, u32 version, ExtensionCallback callback);
void vulkan_destroy();

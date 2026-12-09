#include "engine/init.h"
#include "base.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

static VkInstance engine_vulkan_instance = {};

void vulkan_init(const char* name, u32 version, ExtensionCallback extension_callback) {
    VkApplicationInfo application_info = {
        .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .pNext = nullptr,
        .pApplicationName = name,
        .applicationVersion = version,
        .pEngineName = "tryh4rdengine",
        .engineVersion = TRYH4RDENGINE_VERSION,
        .apiVersion = VK_API_VERSION_1_4
    };

    u32 extension_count = 0;
    char const* const* instance_extensions = extension_callback(&extension_count);

    VkInstanceCreateInfo instance_create_info = {
        .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pNext = nullptr,
        .flags = 0,
        .pApplicationInfo = &application_info,
        .enabledLayerCount = 0,
        .ppEnabledLayerNames = (const char* const*){ nullptr },
        .enabledExtensionCount = extension_count,
        .ppEnabledExtensionNames = instance_extensions,
    };

    VkResult init_result = vkCreateInstance(&instance_create_info, nullptr /* because fuck this */, &engine_vulkan_instance);
    if (init_result != VK_SUCCESS) {
        printf("[vulkan] init failed\n");
        return;
    }

    u32 physical_device_count = 0;
    vkEnumeratePhysicalDevices(engine_vulkan_instance, &physical_device_count, nullptr); // get count
    printf("[vulkan] physical device count:%d\n", physical_device_count);
    VkPhysicalDevice* physical_devices = malloc(physical_device_count * sizeof(VkPhysicalDevice));
    if (vkEnumeratePhysicalDevices(engine_vulkan_instance, &physical_device_count, physical_devices) != VK_SUCCESS) {
        printf("[vulkan] failed to enumerate physical devices\n");
        return;
    }


}

void vulkan_destroy() {
    vkDestroyInstance(engine_vulkan_instance, nullptr);
}

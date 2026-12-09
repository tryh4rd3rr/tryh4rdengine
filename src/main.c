#include "engine/init.h"

#include <SDL3/SDL_init.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>
#include <SDL3/SDL_video.h>

#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

int main() {
    if (!SDL_Init(SDL_INIT_AUDIO | SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_GAMEPAD)) {
        printf("sdl init failed\n");
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("hehe", 800, 600, SDL_WINDOW_VULKAN);

    (void)window;

    vulkan_init("hehe", VK_MAKE_VERSION(1, 0, 0), SDL_Vulkan_GetInstanceExtensions);
}

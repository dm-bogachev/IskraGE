#include <SDL3/SDL.h>

int main(int /*argc*/, char** /*argv*/)
{
    // 1. Initialize the video subsystem (it is responsible for window events).
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return 1;
    }

    SDL_Log("Hello from IskraGE! SDL version: %d.%d.%d",
            SDL_MAJOR_VERSION, SDL_MINOR_VERSION, SDL_MICRO_VERSION);

    // 2. Create a window. Currently without a graphical API: Vulkan will be used for rendering later.
    SDL_Window* window = SDL_CreateWindow("IskraGE", 1280, 720, SDL_WINDOW_RESIZABLE);
    if (!window) {
        SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    // 3. Main loop: wait for events until the user closes the window.
    bool running = true;
    while (running) {
        SDL_Event event;
        // SDL_WaitEvent блокирует поток до прихода события: пока окно пустое,
        // не нужно жечь процессор. В игровом цикле мы позже заменим его на SDL_PollEvent.
        if (SDL_WaitEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
            if (event.type == SDL_EVENT_KEY_DOWN) {
                SDL_Log("Key down: scancode=%d, keycode=%d", event.key.key, event.key.scancode);
                if (event.key.key == SDLK_ESCAPE) {
                    SDL_Log("Escape pressed, exiting.");
                    running = false;
                }
            }
        }
    }

    // 4. Release resources in the reverse order of creation.
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
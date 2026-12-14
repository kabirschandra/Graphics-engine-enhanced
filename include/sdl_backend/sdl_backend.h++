
#pragma once

#include <SDL3/SDL.h>
#include <cstdio>
#include <cstdint>
#include <cstring>

class SDLBackend {

    private:

    int width = 0;
    int height = 0;
    int scale = 1;

    float frameRate = 60.0f;
    double deltaTime = 0.0;

    bool running = false;
    bool initialised = false;

    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    SDL_Texture *texture = nullptr;

    uint64_t frameStart = 0;
    uint64_t performanceFrequency = 0;

    bool keys[SDL_SCANCODE_COUNT] = {};
    bool previousKeys[SDL_SCANCODE_COUNT] = {};

    float mouseX = 0.0f;
    float mouseY = 0.0f;
    float mouseDX = 0.0f;
    float mouseDY = 0.0f;
    float mouseScroll = 0.0f;

    SDL_MouseButtonFlags mouseButtons = 0;
    SDL_MouseButtonFlags previousMouseButtons = 0;


    bool fail(const char *message) {

        std::fprintf(stderr, "%s: %s\n", message, SDL_GetError());
        quit();

        return false;
    }


    void poll_events(void) {

        std::memcpy(previousKeys, keys, sizeof(keys));

        previousMouseButtons = mouseButtons;

        mouseDX = 0.0f;
        mouseDY = 0.0f;
        mouseScroll = 0.0f;

        SDL_Event event;

        while(SDL_PollEvent(&event)) {

            switch(event.type) {

                case SDL_EVENT_QUIT:
                    running = false;
                    break;

                case SDL_EVENT_KEY_DOWN:
                    keys[event.key.scancode] = true;
                    break;

                case SDL_EVENT_KEY_UP:
                    keys[event.key.scancode] = false;
                    break;

                case SDL_EVENT_MOUSE_MOTION:
                    mouseDX += event.motion.xrel / scale;
                    mouseDY += event.motion.yrel / scale;
                    break;

                case SDL_EVENT_MOUSE_WHEEL:
                    mouseScroll += event.wheel.y;
                    break;

                case SDL_EVENT_WINDOW_FOCUS_LOST:
                    std::memset(keys, 0, sizeof(keys));
                    break;
            }
        }

        mouseButtons = SDL_GetMouseState(&mouseX, &mouseY);

        // Convert window coordinates to framebuffer coordinates
        mouseX /= scale;
        mouseY /= scale;
    }


    public:

    SDLBackend(void) = default;

    // Prevent accidental copying of SDL resources
    SDLBackend(const SDLBackend &) = delete;
    SDLBackend &operator=(const SDLBackend &) = delete;


    ~SDLBackend(void) {
        quit();
    }


    bool init(int width, int height, int scale = 1,
              float frameRate = 60.0f,
              const char *title = "Software Renderer") {

        quit();

        if(width <= 0 || height <= 0 || scale <= 0) {
            std::fprintf(stderr, "Invalid framebuffer dimensions\n");
            return false;
        }

        this->width = width;
        this->height = height;
        this->scale = scale;
        this->frameRate = frameRate;

        if(!SDL_Init(SDL_INIT_VIDEO)) {
            return fail("SDL initialisation failed");
        }

        initialised = true;

        window = SDL_CreateWindow(
            title,
            width * scale,
            height * scale,
            0
        );

        if(!window) {
            return fail("Window creation failed");
        }

        renderer = SDL_CreateRenderer(window, nullptr);

        if(!renderer) {
            return fail("Renderer creation failed");
        }

        texture = SDL_CreateTexture(
            renderer,
            SDL_PIXELFORMAT_XRGB8888,
            SDL_TEXTUREACCESS_STREAMING,
            width,
            height
        );

        if(!texture) {
            return fail("Texture creation failed");
        }

        if(!SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST)) {
            return fail("Texture scale mode failed");
        }

        performanceFrequency = SDL_GetPerformanceFrequency();

        deltaTime = 0.0;
        running = true;

        return true;
    }


    bool begin_frame(void) {

        if(!running) {
            return false;
        }

        frameStart = SDL_GetPerformanceCounter();

        poll_events();

        return running;
    }


    void end_frame(const uint32_t *frameBuffer) {

        if(!running) {
            return;
        }

        if(!frameBuffer) {
            std::fprintf(stderr, "Invalid framebuffer pointer\n");
            running = false;
            return;
        }

        if(!SDL_UpdateTexture(texture, nullptr, frameBuffer,
                              width * sizeof(uint32_t))) {
            fail("Texture update failed");
            return;
        }

        if(!SDL_RenderClear(renderer) ||
           !SDL_RenderTexture(renderer, texture, nullptr, nullptr) ||
           !SDL_RenderPresent(renderer)) {

            fail("Rendering failed");
            return;
        }

        double elapsed =
            static_cast<double>(SDL_GetPerformanceCounter() - frameStart)
            / performanceFrequency;

        // A non-positive framerate disables the framerate cap
        if(frameRate > 0.0f) {

            double target = 1.0 / frameRate;

            if(elapsed < target) {

                SDL_DelayPrecise(
                    static_cast<uint64_t>((target - elapsed) * 1e9)
                );
            }
        }

        deltaTime =
            static_cast<double>(SDL_GetPerformanceCounter() - frameStart)
            / performanceFrequency;
    }


    // Keyboard input

    bool key_down(SDL_Scancode key) const {
        return keys[key];
    }

    bool key_pressed(SDL_Scancode key) const {
        return keys[key] && !previousKeys[key];
    }

    bool key_released(SDL_Scancode key) const {
        return !keys[key] && previousKeys[key];
    }


    // Mouse input

    float get_mouse_x(void) const {
        return mouseX;
    }

    float get_mouse_y(void) const {
        return mouseY;
    }

    float get_mouse_dx(void) const {
        return mouseDX;
    }

    float get_mouse_dy(void) const {
        return mouseDY;
    }

    float get_mouse_scroll(void) const {
        return mouseScroll;
    }

    bool mouse_down(uint8_t button) const {
        return (mouseButtons & SDL_BUTTON_MASK(button)) != 0;
    }

    bool mouse_pressed(uint8_t button) const {
        return (mouseButtons & SDL_BUTTON_MASK(button)) &&
               !(previousMouseButtons & SDL_BUTTON_MASK(button));
    }

    bool mouse_released(uint8_t button) const {
        return !(mouseButtons & SDL_BUTTON_MASK(button)) &&
                (previousMouseButtons & SDL_BUTTON_MASK(button));
    }

    void capture_mouse(bool capture) {

        if(window) {
            SDL_SetWindowRelativeMouseMode(window, capture);
        }
    }


    // Timing

    double get_delta_time(void) const {
        return deltaTime;
    }

    double get_fps(void) const {
        return deltaTime > 0.0 ? 1.0 / deltaTime : 0.0;
    }

    void set_framerate(float frameRate) {
        this->frameRate = frameRate;
    }


    // Window management

    int get_width(void) const {
        return width;
    }

    int get_height(void) const {
        return height;
    }

    int get_scale(void) const {
        return scale;
    }

    void set_title(const char *title) {

        if(window) {
            SDL_SetWindowTitle(window, title);
        }
    }

    bool is_running(void) const {
        return running;
    }

    void close(void) {
        running = false;
    }


    // Resource cleanup

    void quit(void) {

        if(texture) {
            SDL_DestroyTexture(texture);
            texture = nullptr;
        }

        if(renderer) {
            SDL_DestroyRenderer(renderer);
            renderer = nullptr;
        }

        if(window) {
            SDL_DestroyWindow(window);
            window = nullptr;
        }

        if(initialised) {
            SDL_Quit();
            initialised = false;
        }

        running = false;

        std::memset(keys, 0, sizeof(keys));
        std::memset(previousKeys, 0, sizeof(previousKeys));

        mouseButtons = 0;
        previousMouseButtons = 0;
    }
};









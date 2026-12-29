#pragma once

#include <SDL2/SDL.h>

#include "periph/gpio.hpp"

namespace dashboard::host {

// Maps one physical dashboard button to a keyboard key.
class SdlKeyInput final : public macfe::periph::DigitalInput {
public:
    explicit SdlKeyInput(SDL_Scancode key) : key_(key) {}

    bool Read() override {
        SDL_PumpEvents();
        return SDL_GetKeyboardState(nullptr)[key_] != 0;
    }

private:
    SDL_Scancode key_;
};

}  // namespace dashboard::host

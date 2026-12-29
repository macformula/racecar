#include <SDL2/SDL.h>

#include <cstdint>
#include <cstdio>

#include "dash_common/Button.hpp"
#include "dash_common/Display.hpp"
#include "generated/can/veh_bus.hpp"
#include "lvgl.h"
#include "mcal/linux/can.hpp"
#include "src/drivers/sdl/lv_sdl_window.h"

#include "sdl_input.hpp"

int main() {
    lv_init();

    lv_display_t* display = lv_sdl_window_create(800, 480);
    if (display == nullptr) {
        std::fprintf(stderr, "Could not create the SDL display.\n");
        return 1;
    }
    lv_sdl_window_set_title(display, "racecar dashboard");

    mcal::lnx::CanBase can_base{"vcan0", false};
    can_base.Setup();
    generated::can::VehBus veh_can{can_base};

    // Tab scrolls, Space confirms. These map to the two physical buttons.
    dashboard::host::SdlKeyInput scroll_key{SDL_SCANCODE_TAB};
    dashboard::host::SdlKeyInput enter_key{SDL_SCANCODE_SPACE};
    Button scroll{scroll_key};
    Button enter{enter_key};

    Display dashboard{enter, scroll, veh_can};
    dashboard.Start();

    uint8_t counter = 0;
    while (true) {
        dashboard.Update(lv_tick_get());
        veh_can.Send(generated::can::TxDashStatus{
            .counter = counter++,
            .state = dashboard.GetState(),
            .profile = dashboard.selected_profile,
        });
        SDL_Delay(20);
    }
}

#include "Display.hpp"

#include "generated/can/pt_bus.hpp"
#include "generated/can/veh_bus.hpp"
Display::Display(Button& enter, Button& scroll, generated::can::VehBus& veh)
    : enter(enter),
      scroll(scroll),
      veh_bus(veh),
      screen_(&profile_select),  //! Useful: drive_mode profile_select
      profile_select(this),
      confirm_menu(this),
      acknowledge_config(this),
      start_hv(this),
      starting_hv(this),
      start_motors(this),
      starting_motors(this),
      start_driving(this),
      drive_mode(this),
      shutdown(this),
      error_screen(this) {}

Display::State Display::GetState() const {
    return state_;
}

void Display::CheckHvShutdown() {
    auto fc_msg = veh_bus.GetRxDashCommand();

    if (!fc_msg.has_value()) {
        return;
    }

    bool hv_shutdown = fc_msg->HvShutdown();

    if (hv_shutdown && state_ != State::SHUTDOWN) {
        //FC Entered Shutdown
        ChangeState(State::SHUTDOWN);
    } else if (!hv_shutdown && prev_hv_shutdown_ && state_ == State::SHUTDOWN) {
        ChangeState(State::PRESS_FOR_HV);
    }

    //FC Finsihed Shutdown, reset the flag
    prev_hv_shutdown_ = hv_shutdown;
}

void Display::ChangeState(State new_state_) {
    // Don't immediately construct the new screen, only set a flag.
    // This prevents a screen from deleting itself during its Update().
    transition_ = new_state_;
}

void Display::Start() {
    // Create the initial screen (as chosen in the constructor)
    screen_->Create();
}

void Display::Update(int time_ms) {
    enter.Update(time_ms);
    scroll.Update(time_ms);

    screen_->Update();

    CheckHvShutdown();

    auto cmd = veh_bus.GetRxDashCommand();
    if (cmd.has_value() && cmd->Reset()) {
        switch (state_) {
            case State::SELECT_PROFILE:
                break;  // don't react if already at initial state
            default:
                shutdown_reason = ShutdownReason::NONE;
                ChangeState(State::SELECT_PROFILE);
                break;
        }
    }

    if (transition_.has_value()) {
        InnerChangeState(transition_.value());
        transition_ = std::nullopt;
    }

    lv_timer_handler();
}

void Display::InnerChangeState(State new_state_) {
    state_ = new_state_;

    switch (state_) {
        using enum State;
            // clang-format off
        case SELECT_PROFILE:        screen_ = &profile_select; break;
        case CONFIRM_SELECTION:     screen_ = &confirm_menu; break;
        case WAIT_SELECTION_ACK:    screen_ = &acknowledge_config; break;
        case PRESS_FOR_HV:          screen_ = &start_hv; break;
        case STARTING_HV:           screen_ = &starting_hv; break;
        case PRESS_FOR_MOTOR:       screen_ = &start_motors; break;
        case STARTING_MOTORS:       screen_ = &starting_motors; break;
        case BRAKE_TO_START:        screen_ = &start_driving; break;
        case RUNNING:               screen_ = &drive_mode; break;
        case SHUTDOWN:              screen_ = &shutdown; break;
        case ERROR:                 screen_ = &error_screen; break;
            // clang-format on
    }

    screen_->Create();
}
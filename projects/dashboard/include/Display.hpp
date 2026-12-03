#pragma once

#include <optional>

#include "AcknowledgeConfig.hpp"
#include "Button.hpp"
#include "ConfirmMenu.hpp"
#include "DriveModeMenu.hpp"
#include "ErrorScreen.hpp"
#include "ProfileSelect.hpp"
#include "Shutdown.hpp"
#include "StartDriving.hpp"
#include "StartHV.hpp"
#include "StartMotors.hpp"
#include "StartingHV.hpp"
#include "StartingMotors.hpp"
#include "generated/can/veh_bus.hpp"
#include "generated/can/veh_messages.hpp"
class Display {
public:
    using State = generated::can::TxDashStatus::State_t;
    using Profile = generated::can::TxDashStatus::Profile_t;

    enum class ShutdownReason {
        NONE,
        CONTACTOR_MISMATCH
    };

    Display(Button& enter, Button& scroll, generated::can::VehBus& veh);

    // CAN and Buttons are public so the ScreenUpdate can access them
    Button enter;
    Button scroll;
    generated::can::VehBus& veh_bus;
    Profile selected_profile = Profile::Default;
    ShutdownReason shutdown_reason = ShutdownReason::NONE;

    void Start();
    void Update(int time_ms);

    void ChangeState(State new_state);
    State GetState() const;

private:
    void InnerChangeState(State new_state);
    void CheckHvShutdown();

    std::optional<State> transition_;
    bool prev_hv_shutdown_ = false;
    State state_ = State::SELECT_PROFILE;
    Screen* screen_;

    ProfileSelect profile_select;
    ConfirmMenu confirm_menu;
    AcknowledgeConfig acknowledge_config;
    StartHV start_hv;
    StartingHV starting_hv;
    StartMotors start_motors;
    StartingMotors starting_motors;
    StartDriving start_driving;
    DriveModeMenu drive_mode;
    Shutdown shutdown;
    ErrorScreen error_screen;
};
#!/usr/bin/env python3
"""Small vehicle-CAN stand-in for the host dashboard.

The real dashboard reacts to DashCommand and telemetry frames from the FC and
BMS. This script sends just enough traffic to walk the UI through profile
selection, HV start, motor start, and the running screen.
"""

import argparse
import time
from pathlib import Path

import can
import cantools

DASH_STATUS = 231
DASH_COMMAND = 230

STATE_NAMES = {
    1: "SELECT_PROFILE",
    2: "CONFIRM_SELECTION",
    3: "WAIT_SELECTION_ACK",
    4: "PRESS_FOR_HV",
    5: "STARTING_HV",
    6: "PRESS_FOR_MOTOR",
    7: "STARTING_MOTORS",
    8: "BRAKE_TO_START",
    9: "RUNNING",
    10: "SHUTDOWN",
    11: "ERROR",
}


def send(bus, db, name, values):
    message = db.get_message_by_name(name)
    data = message.encode(values)
    bus.send(
        can.Message(
            arbitration_id=message.frame_id,
            is_extended_id=message.is_extended_frame,
            data=data,
        )
    )


def find_default_dbc():
    here = Path(__file__).resolve()
    for parent in here.parents:
        candidate = parent / "veh.dbc"
        if candidate.exists():
            return str(candidate)
    return "veh.dbc"


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--channel", default="vcan0")
    parser.add_argument("--dbc", default=find_default_dbc())
    args = parser.parse_args()

    db = cantools.database.load_file(args.dbc)
    bus = can.Bus(interface="socketcan", channel=args.channel)
    last_state = None

    try:
        while True:
            state = None
            while True:
                msg = bus.recv(timeout=0)
                if msg is None:
                    break
                if msg.arbitration_id == DASH_STATUS:
                    raw_state = db.decode_message(
                        msg.arbitration_id, msg.data
                    )["State"]
                    state = getattr(raw_state, "value", raw_state)
                    state = int(state)

            if state != last_state:
                print(f"dashboard: {STATE_NAMES.get(state, state)}", flush=True)
                last_state = state

            send(
                bus,
                db,
                "DashCommand",
                {
                    "ConfigReceived": int(state == 3),
                    "HvStarted": int(state == 5),
                    "MotorStarted": int(state == 7),
                    "DriveStarted": int(state == 8),
                    "Reset": 0,
                    "Errored": 0,
                    "HvShutdown": 0,
                    "HvPrechargePercent": 100,
                    "Speed": 30.0,
                    "HvSocPercent": 80,
                },
            )

            send(
                bus,
                db,
                "BppsSteerDebug",
                {
                    "BppsRawVolt": 1.0,
                    "SteerRawVolt": 1.0,
                    "BppsPercent": 5.0,
                    "SteerPosition": 0.0,
                },
            )

            send(
                bus,
                db,
                "Accumulator_Soc",
                {
                    "PackVoltage": 240,
                    "PrechargeVoltage": 230,
                    "MaxPackVoltage": 245,
                    "SocPercent": 80,
                    "PrechargePercent": 95,
                },
            )

            send(
                bus,
                db,
                "Pack_State",
                {
                    "Pack_Current": 5.0,
                    "Pack_Inst_Voltage": 240.0,
                    "Avg_Cell_Voltage": 3.5,
                    "Populated_Cells": 96,
                },
            )

            send(
                bus,
                db,
                "BmsBroadcast",
                {
                    "ThermModuleNum": 0,
                    "LowThermValue": 25,
                    "HighThermValue": 32,
                    "AvgThermValue": 28,
                    "NumThermEn": 6,
                    "HighThermID": 1,
                    "LowThermID": 0,
                    "Checksum": 0,
                },
            )

            send(
                bus,
                db,
                "InverterStatus",
                {
                    "TempMotorInv1": 40.0,
                    "TempInverterInv1": 35.0,
                    "TempMotorInv2": 41.0,
                    "TempInverterInv2": 36.0,
                },
            )

            send(
                bus,
                db,
                "LvDcdc",
                {
                    "LvBatteryVoltage": 12.5,
                    "BusVoltage": 12.0,
                    "BusCurrent": 2.0,
                },
            )

            time.sleep(0.1)
    except KeyboardInterrupt:
        pass
    finally:
        bus.shutdown()


if __name__ == "__main__":
    main()

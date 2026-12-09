# Dashboard simulator

Runs the dashboard UI on Linux instead of flashing the STM32F469I-DISCO.
The simulator uses the same `lib/dash_common` screen code as the firmware.

## Requirements

- PlatformIO
- C++20 compiler
- `pkg-config`
- SDL2 development headers
- Linux `vcan` support

On Debian/Ubuntu:

```bash
sudo apt install build-essential pkg-config libsdl2-dev
sudo modprobe vcan
```

## Run locally

From `projects/dashboard_sim`:

```bash
pio run
```

In another terminal, create the virtual CAN bus and start the simulator:

```bash
sudo ip link add dev vcan0 type vcan 2>/dev/null || true
sudo ip link set up vcan0

python3 -m venv .venv
.venv/bin/pip install cantools python-can
.venv/bin/python fc_sim.py
```

Then run the dashboard:

```bash
./.pio/build/linux/program
```

Controls:

| Key | Button |
|---|---|
| `Tab` | SCROLL |
| `Space` | ENTER |

## Docker

From the repository root:

```bash
xhost +local:root
docker compose -f projects/dashboard_sim/compose.yaml up --build
```

WSL2/WSLg does not need `xhost`. If `vcan` is not available on the host:

```bash
sudo modprobe vcan
```

## Notes

- `include/lv_conf.h` points at `projects/dashboard/Inc/lv_conf.h` so the
  simulator and firmware use the same LVGL fonts, widgets and rendering setup.
- `fc_sim.py` speaks the same DBC messages as the car. It watches `DashStatus`
  and sends the `DashCommand` acknowledgments needed to walk through the screens.
- This project does not modify or rebuild the STM32 dashboard application.

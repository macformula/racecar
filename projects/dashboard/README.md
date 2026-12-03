# Formula Electric dashboard

LVGL 9.3 dashboard for the STM32F469I-DISCO. The same screen code also runs on
Linux through LVGL's SDL2 driver, which is the fastest way to develop the UI.

## STM32 firmware

```bash
cd projects/dashboard
pio run -e vehicle
pio run -e vehicle -t upload
```

## Run on Linux/Docker

The host build uses SDL2 for the window and `vcan0` for CAN traffic. A small
simulator sends the dashboard and telemetry frames needed to walk through the
screens.

### Linux X11

```bash
# From the repository root
xhost +local:root
docker compose -f projects/dashboard/compose.yaml up --build
```

### WSL2 / WSLg

`DISPLAY` and the X11 socket are forwarded automatically by WSLg:

```bash
docker compose -f projects/dashboard/compose.yaml up --build
```

### Manual Docker commands

```bash
# From the repository root
docker build -f projects/dashboard/Dockerfile -t racecar-dashboard .

docker run --rm \
  --cap-add=NET_ADMIN \
  -e DISPLAY \
  -v /tmp/.X11-unix:/tmp/.X11-unix:rw \
  racecar-dashboard
```

The container creates `vcan0` if it does not exist. If the host does not have
the `vcan` kernel module loaded:

```bash
sudo modprobe vcan
```

### Controls

| Key | Button |
|---|---|
| `Tab` | SCROLL |
| `Space` | ENTER |

Close the SDL window or press `Ctrl+C` to stop.

## Host build without Docker

Prerequisites: PlatformIO, a C++20 compiler, `pkg-config`, SDL2 development
headers, and the `vcan` kernel module.

```bash
sudo modprobe vcan
sudo ip link add dev vcan0 type vcan 2>/dev/null || true
sudo ip link set up vcan0

cd projects/dashboard
pio run -e linux
python3 -m venv .venv
.venv/bin/pip install cantools python-can
.venv/bin/python host/fc_sim.py &
./.pio/build/linux/program
```

The old `run.sh`, `run_dashboard.sh`, `run_simulator.sh`, and `setup.sh` scripts
are legacy and are not used by the host build above.

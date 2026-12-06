#!/bin/sh
set -eu

if ! ip link show vcan0 >/dev/null 2>&1; then
    ip link add dev vcan0 type vcan
fi
ip link set up vcan0

/opt/sim/bin/python /app/fc_sim.py --dbc /app/veh.dbc &
exec /app/dashboard

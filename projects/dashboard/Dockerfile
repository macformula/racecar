FROM ubuntu:24.04 AS build

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    ca-certificates \
    git \
    libsdl2-dev \
    libx11-dev \
    pkg-config \
    python3 \
    python3-venv \
    && rm -rf /var/lib/apt/lists/*

RUN python3 -m venv /opt/pio \
    && /opt/pio/bin/pip install --upgrade pip platformio

WORKDIR /src
COPY lib /src/lib
COPY projects/dashboard /src/projects/dashboard
COPY projects/veh.dbc /src/projects/veh.dbc
COPY projects/pt.dbc /src/projects/pt.dbc
COPY scripts/cangen /src/scripts/cangen

RUN /opt/pio/bin/pio run -e linux -d /src/projects/dashboard

FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates \
    can-utils \
    iproute2 \
    libsdl2-2.0-0 \
    libx11-6 \
    python3 \
    python3-venv \
    && rm -rf /var/lib/apt/lists/*

RUN python3 -m venv /opt/sim \
    && /opt/sim/bin/pip install --upgrade pip cantools python-can

WORKDIR /app
COPY --from=build /src/projects/dashboard/.pio/build/linux/program /app/dashboard
COPY projects/dashboard/host/fc_sim.py /app/fc_sim.py
COPY projects/veh.dbc /app/veh.dbc
COPY projects/dashboard/docker-entrypoint.sh /app/entrypoint.sh
RUN chmod +x /app/entrypoint.sh

ENTRYPOINT ["/app/entrypoint.sh"]

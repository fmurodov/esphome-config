# esphome-config

My [ESPHome](https://esphome.io) device configs, one device per top-level `*.yaml`.

| Device | Hardware | What it does |
|---|---|---|
| `cybersaiyan-badge` | WHY2025 Cyber Saiyan badge (ESP32-C3) | Desk status screen for Home Assistant |
| `esp-seed-c6-1`, `esp-seed-c6-2` | Seeed XIAO ESP32-C6 | Bluetooth proxy |
| `esp-seed-c6-5` | ESP32-C6 + MAX7219 matrix | Clock and weather, Bluetooth proxy |
| `p1-dongle-pro` | SmartStuff P1 Dongle Pro | Smart meter (DSMR) and water meter |
| `plane-radar` | Seeed XIAO ESP32-C6 + Round Display | Nearby aircraft radar, Bluetooth proxy |

`common/base.yaml` holds what every device shares: encrypted API and OTA, IPv6 and Wi-Fi.

## How it syncs

The ESPHome dashboard runs in Kubernetes ([homeops](https://github.com/fmurodov/homeops)). Its `/config`
volume is a clone of this repo: a sidecar commits edits made in the dashboard and pushes them here every
minute, and pulls what is merged to `master`. A device changes only when it is installed from the dashboard.

## Secrets

`secrets.yaml` is not in this repo; it is SOPS-encrypted in homeops. Configs use `!secret` only.

## CI

`yamllint`, `esphome config` for every device with placeholder secrets (`scripts/dummy-secrets.sh`) at the
dashboard's ESPHome version, and `gitleaks`. Renovate bumps the action pins.

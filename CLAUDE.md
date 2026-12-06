# CLAUDE.md

ESPHome configs for the home fleet, one device per top-level `*.yaml`. Read `README.md` for sync, secrets and CI.

- The repo root is the dashboard's `/config`: whatever lands on `master` reaches the dashboard within a minute,
  but a device changes only after it is compiled and flashed from the dashboard. Never claim a device is updated.
- Validate with `./scripts/dummy-secrets.sh && esphome config <file>` (or let CI do it); never `esphome run`.
- The repo is public. Secrets only via `!secret <name>`, never inline; `secrets.yaml` lives in homeops.
  No private domains, addresses, coordinates or people's names in configs, comments, commits or PR text.
- Tunables (entity IDs, pins, brightness) go in `substitutions:` and lambdas use `${name}`.
- Framework is `esp-idf`, except `p1-dongle-pro` on `arduino` because `dsmr` needs it.
- Every device includes `common/base.yaml` (encrypted API and OTA, IPv6, Wi-Fi with fallback AP); don't repeat those keys.
- Devices share data only through Home Assistant (`platform: homeassistant` sensors), never device-to-device.
- Renaming a device: change `name`, add `wifi: use_address: <old>.local` for the first OTA, then drop it.
- `cybersaiyan-badge.yaml` was reverse-engineered from the C firmware in
  [CyberSaiyanIT/why2025-badge](https://github.com/CyberSaiyanIT/why2025-badge): pins in `main/badge/led.h`,
  AW9523B init in `main/badge/led.c`, display SPI pins in `sdkconfig.why2025-badge`.

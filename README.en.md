# Infrared Smart Home — A DIY Infrared Smart Remote Built with ESP32

[日本語](README.md) | English

> A DIY ESP32 infrared remote that works with Alexa: control the lights and air conditioner by voice, and let a presence sensor switch the lights on and off automatically.

## Overview

This project builds an infrared transmitter, similar to commercial smart remotes such as SwitchBot, from an ESP32. Existing home appliances can be controlled by voice through Amazon Alexa without replacing them. A presence sensor and a light sensor also let the room lights turn on and off automatically.

*The detailed documents under `docs/` are written in Japanese.*

## Status

**MVP in progress** (as of November 2026)

- Documentation: requirements, architecture, parts selection, circuit, development environment, and behavior specification are complete.
- Hardware: all parts have been purchased. Building and flashing the ESP32 has been verified; assembly comes next.

See [TODO.md](TODO.md) for detailed progress.

## Highlights

- **Works with existing appliances**: control uses infrared, so no modification or replacement is needed.
- **Voice control**: Alexa and Sinric Pro handle commands such as "turn on the light" or "set the air conditioner to 25 degrees."
- **Context-aware automation**: the light turns on when someone enters a dark room and turns off after the room has been empty for a while. If the presence sensor loses track of someone sleeping, the light still will not turn on in the middle of the night, because automatic turn-on is suspended after a manual turn-off.
- **Documented design process**: requirements → architecture → Architecture Decision Records (ADR) → behavior specification (state diagram), recording what was decided and why.
- **Security considered from the design stage**: secrets are kept out of Git, presence data never leaves the device, and threats and countermeasures are listed.

## System Architecture

```mermaid
flowchart LR
  voice(["Voice"]) --> alexa["Amazon Echo<br/>Alexa"]
  alexa --> sinric["Sinric Pro<br/>(cloud)"]
  sinric -- Wi-Fi --> esp["ESP32<br/>DIY device"]
  sensor["Presence sensor<br/>Light sensor"] --> esp
  esp -- Infrared --> home["Light / Air conditioner"]
```

See [docs/architecture.md](docs/architecture.md) (Japanese) for communication details and component connections.

## Tech Stack

| Category | Used |
|---|---|
| Microcontroller | ESP32-DevKitC-32E (ESP32-WROOM-32E) |
| Language / framework | C++, ESP32 Arduino core 3.3.13 |
| Development environment | VS Code + pioarduino (a PlatformIO fork) |
| Libraries | IRremoteESP8266, SinricPro, BH1750 |
| Sensors | LD2410C (24 GHz mmWave radar), BH1750 (ambient light) |
| Voice integration | Amazon Alexa + Sinric Pro |
| Time | NTP |

## Features (MVP)

*In progress: this section will be updated to match the actual behavior when the MVP is complete.*

- **Voice control**: light (on, off, night light, full brightness) and air conditioner
- **Automatic light on**: turns on when someone enters and the room is dark (night light between 0:00 and 7:00)
- **Automatic light off**: turns off after the room has been empty for 10 minutes
- **Night behavior**: switches to the night light once at midnight if the light is on; turns the light on at 7:00 if someone is in the room

See [docs/behavior.md](docs/behavior.md) (Japanese) for the full rules.

## Requirements

| Type | Items | Details |
|---|---|---|
| Hardware | ESP32 board, IR LED and receiver, presence sensor, light sensor, etc. (parts cost about 2,200 JPY) | [docs/bom.md](docs/bom.md) |
| Software | VS Code, pioarduino, Python 3 | [docs/development.md](docs/development.md) |
| Accounts / devices | Amazon account, Amazon Echo, Sinric Pro account | — |

## Setup

*In progress: these steps will be written after the MVP is complete and verified by setting it up again from scratch.*

1. Set up the development environment ([docs/development.md](docs/development.md))
2. Copy `include/secrets.h.example` to `include/secrets.h` and fill in the Wi-Fi and Sinric Pro values
3. Assemble the circuit ([docs/circuit.md](docs/circuit.md), [docs/pins.md](docs/pins.md))
4. Build and flash the ESP32
5. Configure Sinric Pro and Alexa

## Usage

*In progress*

## Documents (Japanese)

| Document | Contents |
|---|---|
| [docs/requirements.md](docs/requirements.md) | Requirements: goals, MVP scope and non-goals, completion criteria |
| [docs/architecture.md](docs/architecture.md) | Architecture diagram and communication methods |
| [docs/decisions.md](docs/decisions.md) | Architecture Decision Records: Alexa integration, sensor selection, development environment, etc. |
| [docs/behavior.md](docs/behavior.md) | Light behavior specification: state diagram, automatic and manual operation |
| [docs/security.md](docs/security.md) | Security design: risks and countermeasures |
| [docs/bom.md](docs/bom.md) | Bill of materials: part numbers, prices, selection reasons |
| [docs/circuit.md](docs/circuit.md) | Schematic and wiring |
| [docs/pins.md](docs/pins.md) | ESP32 pin assignments |
| [docs/development.md](docs/development.md) | Development environment setup and verified versions |
| [docs/test-checklist.md](docs/test-checklist.md) | Test checklist: order, pass criteria and results of the per-part checks |
| [docs/troubleshooting.md](docs/troubleshooting.md) | Troubleshooting log |
| [TODO.md](TODO.md) | Progress of documents and tasks |

## Known Limitations

- While the light's wall switch is off, infrared commands cannot turn the light on.
- Returning from the night light to normal brightness resets the light's color and brightness to their middle settings.

See "既知の制限" (Known limitations) in [docs/behavior.md](docs/behavior.md) for details.

## Security

- The Wi-Fi password and Sinric Pro keys are stored in `include/secrets.h`, which is excluded from Git by `.gitignore`. The repository contains only a template with empty values (`include/secrets.h.example`).
- Presence data from the sensor is used only inside the ESP32 and is never sent to external services.

See [docs/security.md](docs/security.md) (Japanese) for the list of risks and countermeasures.

## License

Not yet decided (to be chosen before the repository is made public).

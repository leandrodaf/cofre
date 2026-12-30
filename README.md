# Cofre

![The bench of Cofre](preview.png)

A circuit made with [Protobench](https://github.com/3dneweraai/protobench), which runs it with its firmware on an emulated Arduino Uno.

- **To see it run:** [Open in Protobench](https://paginas.leandroferreira.me/protobench/?open=leandrodaf/cofre), in a browser, with nothing to install.
- **To open it:** in Protobench, open `leandrodaf/cofre`.
- **License:** [CERN-OHL-P-2.0](https://spdx.org/licenses/CERN-OHL-P-2.0.html). Anyone may use, study, change and share it.
- **Made by:** 3D New Era AI

![The schematic of Cofre](schematic.svg)

| File | What it is |
| --- | --- |
| `project.json` | The parts and the wires |
| `safe.hex` | The program, compiled |
| `schematic.svg` | The circuit, as a schematic |
| `safe.c` | What the program was made from |

## What to buy

| How many | What | For |
| ---: | --- | --- |
| 1 | Arduino Uno R3, with its USB cable |  |
| 1 | Breadboard, 400 points |  |
| 2 | Resistor 220 Ω | R1, R2 |
| 1 | Green LED, 5 mm | D1 |
| 1 | Red LED, 5 mm | D2 |
| 1 | Membrane keypad 4 × 4 | KP1 |
| 21 | Jumper wires, male to male | 3 black, 2 red, 2 green, 1 yellow, 1 blue, 1 purple, 1 orange, 1 gray, 1 brown, for KP1 |

[Where to buy](https://paginas.leandroferreira.me/protobench/shop/#uno=1&breadboard=1&resistor:220%20%CE%A9=2&led:green=1&led:red=1&keypad=1&jumper:male-male=21): a page with this list, and the stores that have each thing.

## How to wire it

| Part | Leg | Goes in | Joined to |
| --- | --- | --- | --- |
| **R1** Resistor 220 Ω | leg 1 | hole f3 | pin D12 |
|  | leg 2 | hole e3 | D1 + |
| **D1** Green LED, 5 mm | + (long leg) | hole c3 | R1 leg 2 |
|  | − (short leg) | hole c4 | GND |
| **R2** Resistor 220 Ω | leg 1 | hole h6 | pin D11 |
|  | leg 2 | hole e6 | nothing |
| **D2** Red LED, 5 mm | + (long leg) | hole e8 | nothing |
|  | − (short leg) | hole e7 | GND |
| **KP1** Membrane keypad 4 × 4 | R1 | hole c14 | pin D9 |
|  | R2 | hole c15 | pin D8 |
|  | R3 | hole c16 | pin D7 |
|  | R4 | hole c17 | pin D6 |
|  | C1 | hole c18 | pin D5 |
|  | C2 | hole c19 | pin D4 |
|  | C3 | hole c20 | pin D3 |
|  | C4 | hole c21 | pin D2 |

| Wire from | To | Color |
| --- | --- | --- |
| pin D12 | hole j3 | green |
| hole a4 | − rail beside row a, column 4 | black |
| pin D11 | hole j6 | red |
| hole a7 | − rail beside row a, column 7 | black |
| pin D9 | hole e14 | brown |
| pin D8 | hole e15 | red |
| pin D7 | hole e16 | orange |
| pin D6 | hole e17 | yellow |
| pin D5 | hole e18 | green |
| pin D4 | hole e19 | blue |
| pin D3 | hole e20 | purple |
| pin D2 | hole e21 | gray |
| GND | − rail beside row a, column 1 | black |

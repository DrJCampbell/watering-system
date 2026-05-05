# Hardware Design

## 1. Bill of Materials (Prototype)

- 1x Arduino Uno
- 1x Normally closed 3 mm inline solenoid valve (supply voltage per valve spec)
- 1x N-channel logic-level MOSFET (or NPN transistor + resistor)
- 1x Flyback diode (e.g., 1N4007)
- 1x External power supply appropriate for valve current and voltage
- 1x Breadboard + jumper wires
- 1x Water reservoir bottle with screw cap/lid
- 2x 3 mm tubes (air inlet and water outlet)
- 1x Optional soil moisture sensor module
- 1x Enclosure (plastic preferred for prototype)

## 2. Hydraulic Assembly

1. Drill two snug holes in bottle cap.
2. Insert two tubes and seal around holes (silicone sealant/hot glue suitable for prototype).
3. Air tube:
   - Ends just inside cap on bottle interior side.
   - External end left open to atmosphere.
4. Water tube:
   - Internal end reaches near bottle bottom.
   - External end goes to solenoid valve inlet.
5. Valve outlet tube goes to pot/soil target zone.
6. Place reservoir above plant level to enable gravity feed.

## 3. Electrical Wiring (Recommended)

### Control path

- Arduino `D8` -> MOSFET gate (through small resistor, e.g., 100 to 220 ohm).
- MOSFET source -> GND.
- MOSFET drain -> Valve negative terminal.
- Valve positive terminal -> External supply positive.
- External supply negative -> Arduino GND (common ground).

### Flyback protection

- Diode across valve coil terminals:
  - Diode cathode to valve positive.
  - Diode anode to valve negative.

### Optional moisture sensor

- Sensor `AO` -> Arduino `A0`.
- Sensor `VCC` -> 5V.
- Sensor `GND` -> GND.

## 4. Why Driver Stage Is Required

Arduino digital pins cannot safely drive most solenoid coils directly. The MOSFET/transistor handles coil current while the flyback diode suppresses inductive voltage spikes during turn-off.

## 5. Enclosure Guidance

- Keep electronics above any possible leak path.
- Route tubes through grommets for strain relief.
- Leave service access to USB port and wiring.
- Keep moisture sensor cable detachable for replacement.

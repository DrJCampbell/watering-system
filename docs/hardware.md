# Hardware Design

## 1. Bill of Materials (Prototype)

- 1x Arduino Nano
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

- Arduino Nano `D8` -> MOSFET gate (through small resistor, e.g., 100 to 220 ohm).
- MOSFET source -> GND.
- MOSFET drain -> Valve negative terminal.
- Valve positive terminal -> External supply positive.
- External supply negative -> Arduino Nano GND (common ground).

### Flyback protection

- Diode across valve coil terminals:
  - Diode cathode to valve positive.
  - Diode anode to valve negative.

### Optional moisture sensor

- Sensor `AO` -> Arduino Nano `A0`.
- Sensor `VCC` -> 5V.
- Sensor `GND` -> GND.

## 4. Arduino Nano Wiring Map

Use this quick map while wiring on a breadboard.

| System signal | Arduino Nano pin | Notes |
|---|---|---|
| Valve driver control | D8 | Digital output to MOSFET gate resistor |
| Moisture analog input | A0 | Optional sensor analog output |
| Logic/sensor power | 5V | Only for low-current electronics |
| Common ground | GND | Must be shared with valve supply ground |

Text wiring diagram:

```text
Arduino Nano D8 ----[100R]----> MOSFET Gate
Arduino Nano GND ----------------------------+---- MOSFET Source
                                                                   |
External Valve Supply (-) -------------------+

External Valve Supply (+) ---- Valve (+)
Valve (-) -------------------- MOSFET Drain

Flyback diode across valve:
   Cathode -> Valve (+)
   Anode   -> Valve (-)

Optional moisture sensor:
   AO  -> Nano A0
   VCC -> Nano 5V
   GND -> Nano GND
```

## 5. Arduino Nano Power Recommendations

- Preferred split supply for prototype reliability:
   - Power Nano from USB.
   - Power solenoid from a dedicated external supply sized for coil current.
   - Tie grounds together (external supply GND to Nano GND).
- If using one supply for both Nano and valve:
   - Use a regulated 5V rail with enough current margin.
   - Feed Nano through the 5V pin only from a known regulated 5V source.
- If supply voltage is above 5V:
   - Feed Nano through VIN only (typically 7V to 12V input range).
   - Do not connect that higher voltage directly to the 5V pin.
- Avoid brownouts:
   - Keep valve current off Nano IO and off weak USB adapters.
   - Add bulk capacitance near valve supply (for example 100 uF to 470 uF) if switching noise resets the Nano.

## 6. Why Driver Stage Is Required

Arduino digital pins cannot safely drive most solenoid coils directly. The MOSFET/transistor handles coil current while the flyback diode suppresses inductive voltage spikes during turn-off.

## 7. Enclosure Guidance

- Keep electronics above any possible leak path.
- Route tubes through grommets for strain relief.
- Leave service access to USB port and wiring.
- Keep moisture sensor cable detachable for replacement.

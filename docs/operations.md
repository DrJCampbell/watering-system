# Setup and Operations

## 1. Initial Setup Checklist

- Confirm tubing is secure and leak-free.
- Confirm valve orientation (inlet/outlet) is correct.
- Confirm all grounds are common.
- Confirm diode polarity across valve.
- Confirm keepalive LED on `D7` pulses (10 s on / 10 s off).
- Confirm status LED on `D6` turns on when valve is active.
- Confirm reservoir is above plant level.
- Upload firmware and observe serial startup message.

## 2. Daily/Weekly Operation

- Check reservoir level.
- Inspect for drips at cap and valve fittings.
- Verify one watering event occurs per interval.
- Confirm keepalive LED continues pulsing during idle periods.
- Observe soil moisture and plant health.

## 3. Maintenance

- Refill and rinse reservoir periodically.
- Flush tube and valve if flow rate drops.
- Recalibrate after changing bottle height, tube length, or valve.
- Replace moisture probe if readings become unstable.

## 4. Troubleshooting

- Valve does not open:
  - Check external valve power supply.
  - Check MOSFET/transistor wiring and gate/base resistor.
  - Check Arduino pin assignment.
  - Check status LED behavior: if LED turns on but valve does not actuate, suspect driver/power path.
- Valve stays open:
  - Verify logic polarity and that valve is normally closed.
  - Check for driver short or incorrect transistor orientation.
- USB battery pack shuts off unexpectedly:
  - Verify keepalive LED wiring on `D7` and resistor value.
  - Confirm keepalive LED is visibly pulsing about every 10 seconds.
  - If needed, increase keepalive on-time or use a slightly higher current keepalive load.
- No water output despite valve click:
  - Remove trapped air and reprime tubing.
  - Ensure air inlet tube is open to atmosphere.
  - Check for kinks or clogs.
- Overwatering/underwatering:
  - Re-run calibration and adjust `VALVE_OPEN_MS`.

## 5. Deployment Notes

- Use drip tray or waterproof mat beneath electronics during prototype phase.
- Keep a manual shutoff clamp on tube for emergency stop.
- For long unattended runs, test at least one week in supervised conditions first.

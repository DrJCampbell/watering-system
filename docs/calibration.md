# Calibration Guide

## 1. Objective

Determine how many milliseconds the valve should stay open to deliver the target water volume per watering cycle.

## 2. Preparation

- Fill reservoir with clean water.
- Prime tubing so water reaches valve output.
- Place output into a measuring cup.
- Confirm valve opens and closes from firmware.

## 3. Measure Flow per Open Duration

1. Start with `VALVE_OPEN_MS = 10000` (10 s).
2. Run one cycle and measure volume dispensed (mL).
3. Repeat at least 3 times and average the result.
4. Compute approximate flow rate:

$$
\text{flow rate} = \frac{\text{average volume (mL)}}{\text{open time (s)}}
$$

## 4. Compute Target Open Time

For desired volume $V_t$ and measured flow rate $F$:

$$
\text{open time (s)} = \frac{V_t}{F}
$$

Then set:

$$
\text{VALVE\_OPEN\_MS} = 1000 \times \text{open time (s)}
$$

## 5. Verify in Real Conditions

- Run daily schedule for 3 to 5 days.
- Check soil and plant response.
- Fine-tune `VALVE_OPEN_MS` by small increments (5 to 15%).

## 6. Moisture Mode Tuning (Optional)

1. Read serial values from wet and dry soil.
2. Record two ranges:
   - wet baseline
   - dry baseline
3. Choose `MOISTURE_DRY_THRESHOLD` between ranges with margin.
4. Observe false triggers for several cycles and adjust threshold.

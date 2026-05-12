# Prototype refinement on260511

There is an issue with the current prototype that need to be addressed.

The power is supplied by a USB battery pack. The power supply cuts out if insufficient current is drawn for a period of time.

This issue arises from the large amount of time that only the arduino is drawing power. I understand that the arduino draws around 19mA when idle, which is below the threshold for the battery pack to consider it as active. When the solenoid valve is activated, it draws around 500mA, which is above the threshold and allows the battery pack to supply power. However, when the valve is not activated, the battery pack cuts out after a period of time due to the low current draw from the arduino.

I have tested the system using an LED in place of the solenoid valve. I set the LED to turn on for 10 seconds every 20 seconds. This allows the battery pack to remain active and supply power to the arduino, preventing it from cutting out. The LED draws around 20mA when on, which is sufficient to keep the battery pack active.

I would like to modify the project to include a small load, such as an LED, that can be turned on periodically to keep the battery pack active and prevent it from cutting out. This will ensure that the arduino remains powered and can continue to operate the solenoid valve as needed without interruption. The LED can be connected to one of the digital output pins on the arduino, and it can be programmed to turn on for a short duration at regular intervals, similar to how the solenoid valve is activated. This modification will help maintain a consistent power supply to the arduino and ensure the proper functioning of the watering system.

I would also like to include a second LED that will blink when the solenoid valve is activated. This will provide a visual indication that the valve is operating and can help with troubleshooting and monitoring the system. The second LED can be connected to another digital output pin on the arduino, and it can be programmed to blink in sync with the activation of the solenoid valve. This will allow for easy identification of when the valve is active and can help ensure that the watering system is functioning as intended.

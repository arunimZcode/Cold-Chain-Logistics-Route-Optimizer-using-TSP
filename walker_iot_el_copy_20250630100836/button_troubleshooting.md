# Button Troubleshooting Guide

## Quick Test Steps:

1. **Upload the code** to your ESP32
2. **Open Serial Monitor** (115200 baud)
3. **Watch for the button test** that runs on startup
4. **Press the button** during the test and watch the output

## Expected Output:

### During Startup Test:
```
=== BUTTON TEST ===
Press the button to test...
You should see button state changes below:
Button State: HIGH (Raw: 1)
Button State: HIGH (Raw: 1)
*** BUTTON PRESSED! ***
Button State: LOW (Raw: 0)
Button State: LOW (Raw: 0)
Button State: HIGH (Raw: 1)
=== BUTTON TEST COMPLETE ===
```

### During Normal Operation:
```
Button: HIGH | Pressed: NO | Emergency: NO | Distance: 25.3
Button: LOW | Pressed: YES | Emergency: YES | Distance: 25.3
Emergency button pressed!
Email sent successfully!
```

## Common Problems & Solutions:

### 1. Button Always Shows HIGH
**Problem**: Button never registers as pressed
**Solutions**:
- Check wiring: Pin 33 → Button → GND
- Try different button (some buttons are faulty)
- Check if button is momentary (not latching)
- Verify button terminals are clean

### 2. Button Always Shows LOW
**Problem**: Button stuck in pressed state
**Solutions**:
- Check for short circuit to GND
- Verify button isn't stuck mechanically
- Check if button is latching type (should be momentary)

### 3. Button Fluctuates Randomly
**Problem**: Button state changes without pressing
**Solutions**:
- Add external pull-up resistor (10kΩ from Pin 33 to 3.3V)
- Check for loose connections
- Try different GPIO pin (change BUTTON_PIN to 32, 25, or 26)

### 4. Button Works But Email Doesn't Send
**Problem**: Button detected but no emergency email
**Solutions**:
- Check WiFi connection
- Verify email credentials
- Check Serial Monitor for email errors

## Alternative Wiring:

If the current wiring doesn't work, try this alternative:

```
3.3V ──── 10kΩ Resistor ──── Pin 33 ──── Button ──── GND
```

## Test Different Pins:

If Pin 33 doesn't work, try these pins:
- Pin 32
- Pin 25  
- Pin 26
- Pin 27

Change the line:
```cpp
#define BUTTON_PIN 33
```

## Hardware Checklist:

- [ ] Button is SPST momentary (not latching)
- [ ] Button terminals are clean and not oxidized
- [ ] Wiring is secure (no loose connections)
- [ ] Button is properly mounted (not stuck)
- [ ] Using correct GPIO pin (Pin 33 or alternative)
- [ ] No short circuits to GND or 3.3V 
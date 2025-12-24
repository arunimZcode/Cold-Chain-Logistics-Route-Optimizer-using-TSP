# LDR (Light Dependent Resistor) Troubleshooting Guide

## Problem: LDR Always Shows "Dark" Even in Bright Light

### Quick Test Steps:
1. **Upload the code** to your ESP32
2. **Open Serial Monitor** (115200 baud)
3. **Watch for the LDR test** that runs on startup
4. **Cover and uncover the LDR** during the test
5. **Check the readings** in Serial Monitor

### Expected Output:
```
=== LDR CALIBRATION TEST ===
Cover and uncover the LDR to see readings change:
Expected: Low values in bright light, High values in dark
LDR: 500 | Brightness: Bright
LDR: 1500 | Brightness: Medium
LDR: 3000 | Brightness: Dark
LDR: 100 | Brightness: Bright
```

## Common LDR Wiring Configurations:

### Option 1: LDR to GND (Most Common)
```
3.3V ──── LDR ──── Pin 34 ──── 10kΩ Resistor ──── GND
```
**Behavior:**
- Bright light: Low resistance → Low voltage → Low reading (0-1000)
- Dark: High resistance → High voltage → High reading (2000-4095)

### Option 2: LDR to 3.3V
```
3.3V ──── 10kΩ Resistor ──── Pin 34 ──── LDR ──── GND
```
**Behavior:**
- Bright light: Low resistance → High voltage → High reading (2000-4095)
- Dark: High resistance → Low voltage → Low reading (0-1000)

## Troubleshooting Steps:

### 1. Check Current Wiring
**If using Option 1 (LDR to GND):**
- Current code should work correctly
- Low readings = Bright light
- High readings = Dark

**If using Option 2 (LDR to 3.3V):**
- You need to invert the logic in the code
- Change the thresholds or swap the return values

### 2. Test LDR Readings
Run the LDR test and note:
- **Bright light reading**: Should be 0-1000 (Option 1) or 2000-4095 (Option 2)
- **Dark reading**: Should be 2000-4095 (Option 1) or 0-1000 (Option 2)

### 3. Adjust Thresholds
Based on your readings, adjust these values in the code:

```cpp
// For Option 1 (LDR to GND) - Current code
if (ldrVal < 1000) return "Bright";  // Low reading = bright light
if (ldrVal < 2000) return "Medium";  // Medium reading = medium light
return "Dark";                       // High reading = dark

// For Option 2 (LDR to 3.3V) - Inverted logic
if (ldrVal > 3000) return "Bright";  // High reading = bright light
if (ldrVal > 2000) return "Medium";  // Medium reading = medium light
return "Dark";                       // Low reading = dark
```

### 4. Check Hardware Issues
- **LDR not connected properly**: Check all connections
- **Wrong resistor value**: Use 10kΩ resistor
- **LDR damaged**: Try a different LDR
- **Pin 34 issue**: Try different analog pin (Pin 35, 32, 33)

### 5. Alternative Wiring
If current wiring doesn't work, try this simple setup:
```
3.3V ──── LDR ──── Pin 34 ──── 10kΩ ──── GND
```

## Code Fix for Different Wiring:

### If your LDR is wired to 3.3V (Option 2):
```cpp
String getBrightness() {
  int ldrVal = analogRead(LDR_PIN);
  if (ldrVal < 0 || ldrVal > 4095) return "Error";
  
  // For LDR connected to 3.3V
  if (ldrVal > 3000) return "Bright";  // High reading = bright light
  if (ldrVal > 2000) return "Medium";  // Medium reading = medium light
  return "Dark";                       // Low reading = dark
}
```

## Quick Fix:
If you're unsure about your wiring, try this universal approach:
```cpp
String getBrightness() {
  int ldrVal = analogRead(LDR_PIN);
  if (ldrVal < 0 || ldrVal > 4095) return "Error";
  
  // Test both configurations
  if (ldrVal < 1000 || ldrVal > 3000) return "Bright";
  if (ldrVal < 2000) return "Medium";
  return "Dark";
}
```

## Expected Readings:
- **Bright sunlight**: 0-500 (Option 1) or 3500-4095 (Option 2)
- **Indoor light**: 500-1500 (Option 1) or 2500-3500 (Option 2)
- **Dark room**: 2000-4095 (Option 1) or 0-2000 (Option 2)

Run the LDR test and let me know what readings you get in bright light vs dark! 
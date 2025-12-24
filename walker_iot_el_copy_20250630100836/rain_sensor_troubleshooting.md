# Rain Sensor Troubleshooting Guide

## Problem: Rain Sensor Always Shows 0

### Quick Test Steps:
1. **Upload the code** to your ESP32
2. **Open Serial Monitor** (115200 baud)
3. **Watch for the rain sensor test** that runs on startup
4. **Check the readings** in Serial Monitor
5. **Spray water on sensor** and watch for changes

### Expected Output:
```
=== RAIN SENSOR TEST ===
Test rain sensor readings:
Expected: High values (3000-4095) when dry, Low values (0-2000) when wet
Rain: 3500 | Level: None
Rain: 3200 | Level: None
Rain: 800 | Level: Heavy
Rain: 1500 | Level: Moderate
=== RAIN SENSOR TEST COMPLETE ===
```

## Common Rain Sensor Issues & Solutions:

### 1. Rain Sensor Always Shows 0
**Problem**: Sensor reading is always 0 regardless of conditions
**Solutions**:
- **Check wiring**: Pin 23 → A0, 3.3V → VCC, GND → GND
- **Try different pin**: Change `RAIN_SENSOR_PIN` to 21, 22, or 25
- **Check power**: Ensure 3.3V is connected to VCC
- **Test with multimeter**: Check voltage at sensor output

### 2. Rain Sensor Always Shows 4095
**Problem**: Sensor reading is always maximum
**Solutions**:
- **Check wiring**: Ensure GND is properly connected
- **Adjust potentiometer**: Turn the sensitivity knob on the sensor module
- **Check for short circuit**: Look for loose wires touching

### 3. Rain Sensor Readings Don't Change
**Problem**: Readings stay the same when wet/dry
**Solutions**:
- **Clean sensor surface**: Remove dust and dirt
- **Adjust sensitivity**: Turn the potentiometer on the sensor
- **Check sensor orientation**: Mount at 30-45 degree angle
- **Test with more water**: Some sensors need significant water to trigger

## Correct Wiring Diagram:

```
Rain Sensor Module:
┌─────────────────┐
│   Rain Sensor   │
│                 │
│ A0 ──── Pin 23  │
│ VCC ──── 3.3V   │
│ GND ──── GND    │
└─────────────────┘
```

## Alternative Wiring (if Pin 23 doesn't work):

### Option 1: Pin 21
```cpp
#define RAIN_SENSOR_PIN 21
```

### Option 2: Pin 22
```cpp
#define RAIN_SENSOR_PIN 22
```

### Option 3: Pin 25
```cpp
#define RAIN_SENSOR_PIN 25
```

## Rain Sensor Calibration:

### Step 1: Dry Calibration
1. Place sensor in dry conditions
2. Note the reading (should be 3000-4095)
3. Adjust `RAIN_THRESHOLD` in code:
```cpp
const int RAIN_THRESHOLD = 2500; // Set between dry and wet readings
```

### Step 2: Wet Calibration
1. Spray water on sensor surface
2. Note the reading (should be 0-2000)
3. Ensure threshold is between dry and wet values

### Step 3: Test Different Water Amounts
- **Light rain**: Should show 1500-2500
- **Moderate rain**: Should show 500-1500
- **Heavy rain**: Should show 0-500

## Code Adjustments:

### If your sensor works differently:
```cpp
// For sensors that read HIGH when wet
String getRainLevel(int rainValue) {
  if (rainValue == -1) return "Error";
  if (rainValue < 1000) return "None";    // Low reading = dry
  if (rainValue < 2000) return "Light";   // Medium reading = light rain
  if (rainValue < 3000) return "Moderate"; // High reading = moderate rain
  return "Heavy";                         // Very high reading = heavy rain
}
```

### Adjust thresholds based on your sensor:
```cpp
const int RAIN_THRESHOLD = 1500; // Adjust this value based on your sensor
```

## Hardware Troubleshooting:

### 1. Check Sensor Module
- **Look for potentiometer**: Most rain sensor modules have a sensitivity adjustment
- **Check for damage**: Look for broken traces or components
- **Test with multimeter**: Measure voltage at A0 pin

### 2. Check ESP32 Pin
- **Pin 23 might be reserved**: Try different analog pins
- **Check pin mode**: Ensure pin is set as INPUT
- **Test with simple analogRead**: Create a simple test sketch

### 3. Power Issues
- **Voltage level**: Ensure sensor gets 3.3V (not 5V)
- **Current draw**: Rain sensors typically use 5-10mA
- **Stable power**: Use a good quality power supply

## Simple Test Sketch:

If the main code doesn't work, try this simple test:

```cpp
void setup() {
  Serial.begin(115200);
  pinMode(23, INPUT); // Rain sensor pin
}

void loop() {
  int rainValue = analogRead(23);
  Serial.printf("Rain Sensor: %d\n", rainValue);
  delay(1000);
}
```

## Expected Behavior:

### Normal Operation:
- **Dry sensor**: 3000-4095 (shows "None" on OLED)
- **Light moisture**: 2000-3000 (shows "Light" on OLED)
- **Moderate rain**: 1000-2000 (shows "Moderate" on OLED)
- **Heavy rain**: 0-1000 (shows "Heavy" on OLED)

### OLED Display:
- Rain level will show on the OLED display
- **No buzzer** will sound for rain (as requested)
- Only obstacles and smoke will trigger buzzer

## Quick Fix Summary:

1. **Check wiring**: Pin 23 → A0, 3.3V → VCC, GND → GND
2. **Try different pin**: Change to Pin 21, 22, or 25
3. **Adjust potentiometer**: Turn sensitivity knob on sensor module
4. **Clean sensor**: Remove dust and dirt from sensor surface
5. **Test with water**: Spray water and watch Serial Monitor for changes

The rain sensor will now only show on the OLED display without triggering the buzzer, as requested! 
# Sensor Connections Guide

## Complete Wiring Diagram

```
ESP32 Pin Connections:
┌─────────────────────────────────────────────────────────────┐
│ ESP32 Development Board                                     │
├─────────────────────────────────────────────────────────────┤
│ Pin 14  ──── TRIG (Ultrasonic Sensor)                       │
│ Pin 27  ──── ECHO (Ultrasonic Sensor)                       │
│ Pin 12  ──── BUZZER (+)                                     │
│ Pin 13  ──── VIBRATION MOTOR (+)                            │
│ Pin 34  ──── LDR (Light Sensor)                             │
│ Pin 35  ──── PULSE SENSOR                                   │
│ Pin 32  ──── BUTTON ──── GND                                │
│ Pin 25  ──── IR SENSOR SIGNAL                               │
│ Pin 26  ──── MQ-2 SMOKE SENSOR ANALOG                       │
│ Pin 22  ──── RAIN SENSOR ANALOG                             │
│ Pin 39  ──── MQ-2 SMOKE SENSOR DIGITAL (Optional)           │
│ 3.3V    ──── VCC for all sensors                            │
│ GND     ──── GND for all sensors                            │
└─────────────────────────────────────────────────────────────┘
```

## Individual Sensor Connections

### 1. IR Obstacle Sensor (HC-SR501 or similar)
```
ESP32 Pin 25 ──── Signal Pin
3.3V         ──── VCC
GND          ──── GND
```

**Features:**
- Detects obstacles at 2-30cm range
- Digital output (HIGH/LOW)
- Adjustable sensitivity and delay
- Works in dark/light conditions

### 2. MQ-2 Smoke Sensor
```
ESP32 Pin 26 ──── Analog Output (A0)
ESP32 Pin 39 ──── Digital Output (D0) - Optional
3.3V         ──── VCC
GND          ──── GND
```

**Features:**
- Detects smoke, LPG, propane, methane, alcohol, hydrogen
- Analog output (0-4095) for precise readings
- Digital output for simple on/off detection
- Warm-up time: 24-48 hours for first use, 20 seconds for subsequent uses

### 3. Rain Sensor Module
```
ESP32 Pin 22 ──── Analog Output (A0)
3.3V         ──── VCC
GND          ──── GND
```

**Features:**
- Detects rain/water on sensor surface
- Analog output (0-4095) - lower values = more rain
- Adjustable sensitivity via potentiometer
- Works best when mounted at 30-45 degree angle

## Sensor Calibration

### MQ-2 Smoke Sensor Calibration
1. **Clean Air Calibration:**
   - Place sensor in clean air for 24 hours
   - Note the baseline reading (should be around 100-500)
   - Adjust `SMOKE_THRESHOLD` in code

2. **Test with Smoke:**
   - Use a lighter or incense stick
   - Note the reading when smoke is detected
   - Set threshold between baseline and smoke reading

### Rain Sensor Calibration
1. **Dry Condition:**
   - Note reading in dry conditions (should be 3000-4095)
   - Adjust `RAIN_THRESHOLD` in code

2. **Wet Condition:**
   - Spray water on sensor
   - Note reading when wet (should be 0-2000)
   - Set threshold between dry and wet readings

## Code Adjustments

### Threshold Values
```cpp
const int SMOKE_THRESHOLD = 2000;    // Adjust based on your sensor
const int RAIN_THRESHOLD = 2000;     // Adjust based on your sensor
const int IR_DISTANCE_THRESHOLD = 10; // cm
```

### Sensor Functions
```cpp
// Read IR obstacle sensor
bool readIRSensor() {
  int irValue = digitalRead(IR_SENSOR_PIN);
  return (irValue == LOW); // Most IR sensors return LOW when obstacle detected
}

// Read smoke sensor
int readSmokeSensor() {
  int smokeValue = analogRead(SMOKE_SENSOR_PIN);
  if (smokeValue < 0 || smokeValue > 4095) return -1;
  return smokeValue;
}

// Read rain sensor
int readRainSensor() {
  int rainValue = analogRead(RAIN_SENSOR_PIN);
  if (rainValue < 0 || rainValue > 4095) return -1;
  return rainValue;
}
```

## Troubleshooting

### IR Sensor Not Working
- Check wiring: Signal → Pin 25, VCC → 3.3V, GND → GND
- Adjust sensitivity potentiometer on sensor
- Test with different objects at various distances
- Some IR sensors have different logic (HIGH when obstacle detected)

### Smoke Sensor Issues
- Allow 24-48 hours warm-up time for first use
- Check wiring: A0 → Pin 26, VCC → 3.3V, GND → GND
- Calibrate in clean air environment
- Test with lighter or incense stick

### Rain Sensor Issues
- Check wiring: A0 → Pin 22, VCC → 3.3V, GND → GND
- Adjust sensitivity potentiometer on sensor
- Mount at 30-45 degree angle for best results
- Clean sensor surface if readings are inconsistent

## Power Requirements

### Total Current Draw
- ESP32: ~100-200mA
- Ultrasonic Sensor: ~15mA
- IR Sensor: ~30mA
- MQ-2 Sensor: ~150mA (heater)
- Rain Sensor: ~5mA
- OLED Display: ~20mA
- Buzzer: ~30mA (when active)
- Vibration Motor: ~50mA (when active)

**Total: ~400-500mA** - Use a 5V/1A power supply for reliable operation.

## Pin Compatibility

### ESP32 Pin Notes
- **Pin 22**: GPIO22, supports analog input
- **Pin 39**: Input only, no internal pull-up/pull-down
- **Pin 34**: Input only, no internal pull-up/pull-down
- **Pin 35**: Input only, no internal pull-up/pull-down

### Alternative Pins
If any pins don't work, try these alternatives:
- IR Sensor: Pin 23, 19, 18
- Smoke Sensor: Pin 21, 23, 19
- Rain Sensor: Pin 21, 23, 19, 18 
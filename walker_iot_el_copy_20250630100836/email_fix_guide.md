# ESP_Mail_Client Library Fix Guide

## Problem: Linker Error with ESP_Mail_Client

You're experiencing linker errors like:
```
bad reloc symbol index (0xc50000 >= 0x12) for offset 0x5a0c0b26 in section `.debug_frame'
```

This is a common compatibility issue between the ESP_Mail_Client library and the ESP32 toolchain.

## Solution 1: Update ESP_Mail_Client Library (Recommended)

### Step 1: Remove Current Library
1. Open Arduino IDE
2. Go to **Tools** → **Manage Libraries**
3. Search for "ESP Mail Client"
4. Click **Remove** if installed
5. Close Arduino IDE

### Step 2: Install Latest Version
1. Open Arduino IDE
2. Go to **Tools** → **Manage Libraries**
3. Search for "ESP Mail Client"
4. Install the latest version (should be 3.5.0 or newer)
5. Restart Arduino IDE

### Step 3: Alternative Installation Method
If the library manager doesn't work:
1. Go to: https://github.com/mobizt/ESP-Mail-Client
2. Download the latest release
3. Extract to your Arduino libraries folder:
   - Windows: `C:\Users\[YourName]\Documents\Arduino\libraries\`
   - Mac: `~/Documents/Arduino/libraries/`
   - Linux: `~/Arduino/libraries/`

## Solution 2: Use Alternative Email Library

### Option A: SMTP_Client Library
```cpp
#include <WiFi.h>
#include <HTTPClient.h>

// Replace ESP_Mail_Client with simple HTTP POST to email service
void sendAlertEmail(float distance, float lat, float lng, String brightness, int pulse, bool isEmergency, bool irObstacle = false, int smokeLevel = -1, int rainLevel = -1) {
  if (!connectWiFi()) return;
  
  HTTPClient http;
  http.begin("https://api.emailjs.com/api/v1.0/email/send");
  http.addHeader("Content-Type", "application/json");
  
  String jsonData = "{\"service_id\":\"your_service_id\",\"template_id\":\"your_template_id\",\"user_id\":\"your_user_id\",\"template_params\":{\"to_email\":\"" + String(RECIPIENT_EMAIL) + "\",\"message\":\"Alert: " + String(isEmergency ? "EMERGENCY" : "Obstacle") + "\"}}";
  
  int httpResponseCode = http.POST(jsonData);
  if (httpResponseCode > 0) {
    Serial.println("Email sent via HTTP API");
  } else {
    Serial.println("Email failed");
  }
  http.end();
}
```

### Option B: IFTTT Webhook
```cpp
void sendAlertEmail(float distance, float lat, float lng, String brightness, int pulse, bool isEmergency, bool irObstacle = false, int smokeLevel = -1, int rainLevel = -1) {
  if (!connectWiFi()) return;
  
  HTTPClient http;
  String url = "https://maker.ifttt.com/trigger/smart_assistant_alert/with/key/YOUR_IFTTT_KEY";
  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  
  String jsonData = "{\"value1\":\"" + String(isEmergency ? "EMERGENCY" : "Alert") + "\",\"value2\":\"" + String(distance) + "cm\",\"value3\":\"" + brightness + "\"}";
  
  int httpResponseCode = http.POST(jsonData);
  if (httpResponseCode > 0) {
    Serial.println("Alert sent via IFTTT");
  } else {
    Serial.println("IFTTT alert failed");
  }
  http.end();
}
```

## Solution 3: Fix Toolchain Issues

### Step 1: Update ESP32 Board Package
1. Open Arduino IDE
2. Go to **Tools** → **Board** → **Boards Manager**
3. Search for "ESP32"
4. Update to the latest version (2.0.14 or newer)
5. Restart Arduino IDE

### Step 2: Clear Build Cache
1. Close Arduino IDE
2. Delete the build cache folder:
   - Windows: `C:\Users\[YourName]\AppData\Local\Arduino15\cache\`
   - Mac: `~/Library/Arduino15/cache/`
   - Linux: `~/.arduino15/cache/`
3. Restart Arduino IDE

### Step 3: Check Compiler Settings
In Arduino IDE, go to **Tools** and ensure:
- **Arduino IDE**: Latest version (2.3.0 or newer)
- **ESP32 Board Package**: Latest version
- **Compiler**: GCC 8.4.0 or newer

## Solution 4: Temporary Workaround

If you need email functionality immediately, use the current code with these modifications:

1. **Comment out the email include** (already done in the updated code)
2. **Use Serial output** for debugging (already implemented)
3. **Add HTTP-based email** using one of the alternatives above

## Testing the Fix

### Step 1: Upload the Modified Code
The current code should compile without errors since email functionality is disabled.

### Step 2: Test All Sensors
1. Upload the code
2. Open Serial Monitor (115200 baud)
3. Test each sensor:
   - Button press
   - LDR light/dark detection
   - Ultrasonic distance
   - IR obstacle detection
   - Smoke sensor
   - Rain sensor

### Step 3: Re-enable Email (After Fix)
Once you've fixed the library issue:
1. Uncomment the `#include <ESP_Mail_Client.h>` line
2. Replace the `sendAlertEmail` function with the original version
3. Test email functionality

## Alternative Email Services

If Gmail SMTP continues to have issues, try these alternatives:

### 1. SendGrid
```cpp
#define SMTP_HOST "smtp.sendgrid.net"
#define SMTP_PORT 587
#define AUTHOR_EMAIL "your-verified-sender@domain.com"
#define AUTHOR_PASSWORD "your-sendgrid-api-key"
```

### 2. Mailgun
```cpp
#define SMTP_HOST "smtp.mailgun.org"
#define SMTP_PORT 587
#define AUTHOR_EMAIL "your-verified-sender@domain.com"
#define AUTHOR_PASSWORD "your-mailgun-api-key"
```

### 3. Outlook/Hotmail
```cpp
#define SMTP_HOST "smtp-mail.outlook.com"
#define SMTP_PORT 587
#define AUTHOR_EMAIL "your-outlook-email@outlook.com"
#define AUTHOR_PASSWORD "your-app-password"
```

## Quick Fix Summary

1. **Immediate**: Use the current code (email disabled) - it will compile and work
2. **Short-term**: Update ESP_Mail_Client library to latest version
3. **Long-term**: Consider alternative email libraries or HTTP-based solutions

The current code will work perfectly for all sensor functionality, just without email alerts. You can add email back once the library issue is resolved. 
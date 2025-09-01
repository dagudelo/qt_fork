#include "WiFiDisplay.h"
#include "WiFiClient.h"

// Replace with your Wi-Fi credentials
const char* ssid = "Agudelo Bonilla Mesh";
const char* password = "V1CT0R1446U5T1N";

// Array of Raspberry Pi IP addresses
// IMPORTANT: Replace these with the actual IP addresses of your Raspberry Pis
const char* raspberryPiIPs[] = {
  "192.168.10.36",
  "192.168.10.39",
  "192.168.10.20",
  "192.168.10.18",
  "192.168.10.43",
  "192.168.10.23"
 // Add more as needed
};
const int numRaspberryPis = sizeof(raspberryPiIPs) / sizeof(raspberryPiIPs[0]);

const int raspberryPiPort = 6000;

WiFiDisplay display;
IPFetcherClient ipClient;

void setup() {
  Serial.begin(115200);
  display.init();
  ipClient.connectWiFi(ssid, password);
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    for (int i = 0; i < numRaspberryPis; i++) {
      RPiData data = ipClient.getRPiData(raspberryPiIPs[i], raspberryPiPort);

      int textHeight = 100; // Base height for RPi data
      bool hasMetrics = (String(raspberryPiIPs[i]) == "192.168.10.36");
      if (hasMetrics) {
        textHeight += 60; // Add height for metrics data
      }

      display.createSprite(128, textHeight);
      display.clearSprite();

      if (data.error.length() > 0) {
        display.displayText("Error: ", 0, 0);
        display.displayText(data.error, 0, 20);
      } else {
        display.displayText("Host: " + data.hostname, 0, 0);
        display.displayText("IP: " + data.ipAddress, 0, 20);
        display.displayText("CPU: " + String(data.cpuLoadPercent) + "%", 0, 40);
        display.displayText("Mem: " + String(data.memPercent) + "%", 0, 60);
        display.displayText("Temp: " + String(data.coreTempCelsius) + "C", 0, 80);
        if (data.coreTempCelsius > 60.0) {
          display.drawRedDot(100, 90, 8);
        }

        if (hasMetrics) {
          MetricsData metrics = ipClient.getMetricsData(raspberryPiIPs[i], 8000);
          if (metrics.error.length() == 0) {
            display.displayText("Hum: " + String(metrics.humidity) + "%", 0, 100);
            if (metrics.humidity > 49.0) {
              display.drawBlueCircle(100, 110, 8);
            }
            display.displayText("Press: " + String(metrics.pressure), 0, 120);
            display.displayText("Gas: " + String(metrics.gas_resistance), 0, 140);
          }
        }
      }

      if (textHeight > 128) {
        // Scrolling needed
        int scroll_duration = 4000; // 4 seconds for scrolling
        int delay_per_frame = 20;
        int num_frames = scroll_duration / delay_per_frame;
        int scroll_range = textHeight - 128;
        for (int j = 0; j <= num_frames; j++) {
          int y_offset = - (scroll_range * j) / num_frames;
          display.pushSprite(0, y_offset);
          delay(delay_per_frame);
        }
        delay(1000); // Hold the last frame for 1 second
      } else {
        // No scrolling needed
        display.pushSprite(0, 0);
        delay(5000);
      }

      display.deleteSprite();
    }
  } else {
    display.createSprite(128, 128);
    display.clearSprite();
    display.displayText("WiFi Disconnected", 0, 0);
    display.pushSprite(0,0);
    display.deleteSprite();
    ipClient.connectWiFi(ssid, password); // Try to reconnect
  }
  delay(1000); // Short delay before re-checking WiFi status
}

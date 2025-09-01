#ifndef WIFI_CLIENT_H
#define WIFI_CLIENT_H

#include <WiFi.h>
#include <HTTPClient.h>

// New struct to hold parsed data
struct RPiData {
  String ipAddress;
  String hostname;
  float cpuLoadPercent;
  float memTotalMB;
  float memUsedMB;
  float memPercent;
  float coreTempCelsius;
  String error; // To store parsing or HTTP errors
};

struct MetricsData {
  float temperature;
  float humidity;
  float pressure;
  float gas_resistance;
  String error;
};

class IPFetcherClient {
public:
  void connectWiFi(const char* ssid, const char* password);
  RPiData getRPiData(const char* host, int port);
  MetricsData getMetricsData(const char* host, int port);
};

#endif
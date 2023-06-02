#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include "HTTPClient.h"
#include <string>
#include <sstream>

class Network
{

private:
    WiFiClient client;
    HTTPClient http;
    const char *ssid;
    const char *password;
    const char *url;

public:
    Network(const char *ssid, const char *password, const char *url);
    Network(Network &orig);
    ~Network() = default;
    
    void initialize_connection();
    bool send_json_to_webserver(const std::string &);
    void end_transmission(const std::string &);
    void start_transmission(const std::string &);
    bool is_connected();
    String url_encode(const String &str);
};

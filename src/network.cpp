#include <network.h>

Network::Network(const char *ssid, const char *password, const char *url) : ssid(ssid), password(password), url(url)
{
}

void Network::initialize_connection()
{
    WiFi.setAutoConnect(true);
    WiFi.setAutoReconnect(true);
    WiFi.begin(ssid, password);
    // Serial.print("Connecting");
    unsigned long s = millis();
    while (!(this->is_connected()) && (millis() - s < 15000))
    {
        // Serial.print(".");
        // delay(1000);
    }
    // Serial.println("Connected to WiFi");
}

bool Network::send_json_to_webserver(const std::string &data)
{
    if (this->is_connected())
    {
       
        this->http.begin(this->client, this->url + url_encode(data.c_str()));
        //Serial.print(this->url + url_encode(data.c_str()));
        this->http.addHeader("Content-Type", "application/x-www-form-urlencoded");
        int httpResponseCode = this->http.POST(data.c_str());
        //Serial.print("HTTP Response code: ");
        //Serial.println(httpResponseCode);
        this->http.end();
        return httpResponseCode == 200;
    }
    return false;
}

void Network::start_transmission(const std::string &streckenname)
{
    std::string jsonString = "";
    std::stringstream jsonStringStream(jsonString);
    jsonStringStream << "{" << '"' << "Strecke" << '"' << ":" << '"' << streckenname << '"' << ',' << '"' << "Aktion" << '"' << ":" << '"' << "Start" << '"' << "}\n";
    send_json_to_webserver(jsonStringStream.str().c_str());
}

void Network::end_transmission(const std::string &streckenname)
{
    std::string jsonString = "";
    std::stringstream jsonStringStream(jsonString);
    jsonStringStream << "{" << '"' << "Strecke" << '"' << ":" << '"' << streckenname << '"' << ',' << '"' << "Aktion" << '"' << ":" << '"' << "Stop" << '"' << "}\n";
    send_json_to_webserver(jsonStringStream.str().c_str());
}

bool Network::is_connected()
{
    return (WiFi.status() == WL_CONNECTED);
}

String Network::url_encode(const String &str)
{
    String encodedString = "";
    char c;
    char code0;
    char code1;
    for (size_t i = 0; i < str.length(); i++)
    {

        c = str.charAt(i);
        if (c == ' ')
        {
            encodedString += '+';
        }
        else if (isalnum(c))
        {
            encodedString += c;
        }
        else
        {
            code1 = (c & 0xf) + '0';
            if ((c & 0xf) > 9)
            {
                code1 = (c & 0xf) - 10 + 'A';
            }
            c = (c >> 4) & 0xf;
            code0 = c + '0';
            if (c > 9)
            {
                code0 = c - 10 + 'A';
            }
            encodedString += '%';
            encodedString += code0;
            encodedString += code1;
        }
        yield();
    }
    return encodedString;
}

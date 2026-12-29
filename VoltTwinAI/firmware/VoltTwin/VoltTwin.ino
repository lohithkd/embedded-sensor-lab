#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>
const char* ssid="YOUR_WIFI";
const char* password="YOUR_PASSWORD";
const char* endpoint="http://YOUR_PC_IP:5000/api/readings";
const char* key="YOUR_API_KEY";
const int voltagePin=34,currentPin=35,dhtPin=4;
DHT dht(dhtPin,DHT11);
const float divider=5.0f,currentOffset=1.65f,currentSensitivity=0.1221f;
float averageVolts(int pin){uint32_t sum=0;for(int i=0;i<50;i++){sum+=analogReadMilliVolts(pin);delay(2);}return sum/50000.0f;}
void setup(){Serial.begin(115200);dht.begin();analogReadResolution(12);analogSetPinAttenuation(voltagePin,ADC_11db);analogSetPinAttenuation(currentPin,ADC_11db);WiFi.begin(ssid,password);}
void loop(){if(WiFi.status()!=WL_CONNECTED){WiFi.reconnect();delay(3000);return;}float v=averageVolts(voltagePin)*divider;float i=(averageVolts(currentPin)-currentOffset)/currentSensitivity;float t=dht.readTemperature();if(!isnan(t)){char body[128];snprintf(body,sizeof(body),"{\"voltage\":%.3f,\"current\":%.3f,\"temperature\":%.2f}",v,i,t);HTTPClient http;http.begin(endpoint);http.setTimeout(3000);http.addHeader("Content-Type","application/json");http.addHeader("X-API-Key",key);Serial.println(http.POST(body));http.end();}delay(3000);}

#ifndef NETWORK_H
#define NETWORK_H

#include <Arduino.h>
#include <WiFiClient.h>
#include <PubSubClient.h>

extern WiFiClient espClient;
extern PubSubClient mqtt;

void connectWiFi();
void setupMQTT();     // once in setup()
void connectMQTT();   // retry from loop() while !mqtt.connected()
void mqttCallback(char* topic, byte* payload, unsigned int length);

#endif

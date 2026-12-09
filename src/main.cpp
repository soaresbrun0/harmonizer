#include <Arduino.h>

#include "harmonizer/config/smart_hub.h"
#include "harmonizer/config/network.h"
#include "harmonizer/config/mqtt.h"
#include "harmonizer/home_assistant.h"
#include "harmonizer/metrics.h"
#include "harmonizer/smart_hub.h"
#include "harmonizer/network.h"
#include "harmonizer/portal.h"

void setup() {
    Serial.begin(115200);

    if (!Harmonizer::Metrics::setup()) {
        Serial.println("Failed to setup Metrics.");
        while (1); // halt execution
    }

    if (!Harmonizer::SmartHub::setup()) {
        Serial.println("Failed to setup Smart Hub.");
        while (1); // halt execution
    }

    auto smartHubConfig = Harmonizer::Config::SmartHub();
    smartHubConfig.load();
    if (smartHubConfig.isValid()) {
        Harmonizer::SmartHub::startListening(smartHubConfig.endpoint);
    }

    auto networkConfig = Harmonizer::Config::Network();
    networkConfig.load();
    if (networkConfig.isValid()) {
        Harmonizer::Network::setup(networkConfig);
    }
    
    if (!Harmonizer::Portal::setup()) {
        Serial.println("Failed to setup config portal.");
        while (1); // halt execution
    }

    // MQTT is best-effort: a failed broker connection retries in the
    // background and must never block the portal.
    auto mqttConfig = Harmonizer::Config::Mqtt();
    mqttConfig.load();
    if (mqttConfig.isValid()) {
        Harmonizer::HomeAssistant::setup(mqttConfig);
    }
}

void loop() {
    Harmonizer::Network::loop();
    Harmonizer::Metrics::loop();
    Harmonizer::SmartHub::loop();
    Harmonizer::Portal::loop();
    Harmonizer::HomeAssistant::loop();
}
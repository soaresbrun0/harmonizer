#include "harmonizer/network.h"

#include <Arduino.h>
#include <WiFi.h>

// Retained so loopWiFi() can keep retrying after a drop, even if the
// first connect failed (e.g. the AP was down at boot).
static Harmonizer::Config::Network storedConfig;
static unsigned long disconnectedSinceMillis = 0;
static unsigned long lastReconnectAttemptMillis = 0;

static void onWiFiDisconnected(arduino_event_id_t event, arduino_event_info_t info) {
    (void)event;
    const auto &d = info.wifi_sta_disconnected;
    Serial.printf("Wi-Fi disconnected from %02X:%02X:%02X:%02X:%02X:%02X, RSSI %d dBm, reason %d\n",
                  d.bssid[0], d.bssid[1], d.bssid[2], d.bssid[3], d.bssid[4], d.bssid[5],
                  d.rssi, d.reason);
    if (disconnectedSinceMillis == 0) {
        disconnectedSinceMillis = millis();
    }
}

static bool connectWiFi(const char *ssid, const char *password, bool reconnecting = false) {
    Serial.print("Connecting to Wi-Fi... ");
    WiFi.mode(WIFI_MODE_STA);
    // Modem sleep drops idle stations on some APs; the board is mains
    // powered, so keep the radio awake.
    WiFi.setSleep(false);
    // Enable before begin(), not only after a successful connect: on a
    // failed first connect the old code never enabled it at all.
    WiFi.setAutoReconnect(true);
    // Fast scan (the default) stops at the first AP matching the SSID,
    // which on a multi-AP network can latch onto a distant AP. Scan all
    // channels and pick the strongest (sort by signal is the default);
    // connects take a second or two longer, fine for a mains-powered hub.
    WiFi.setScanMethod(WIFI_ALL_CHANNEL_SCAN);
    if (!reconnecting) {
        WiFi.onEvent(onWiFiDisconnected, ARDUINO_EVENT_WIFI_STA_DISCONNECTED);
    }
    if (password == nullptr || password[0] == '\0') {
        WiFi.begin(ssid); // open network
    } else {
        WiFi.begin(ssid, password);
    }

    if (reconnecting) {
        // Don't block the main loop waiting; loopWiFi() checks
        // WiFi.isConnected() on the next pass.
        return true;
    }

    if (WiFi.waitForConnectResult() != WL_CONNECTED) {
        Serial.println("Failed!");
        return false;
    }

    disconnectedSinceMillis = 0;
    Serial.println("Done!");
    return true;
}

static void loopWiFi() {
    if (!storedConfig.isValid()) {
        return;
    }
    if (WiFi.isConnected()) {
        disconnectedSinceMillis = 0;
        return;
    }

    unsigned long now = millis();
    if (disconnectedSinceMillis == 0) {
        disconnectedSinceMillis = now;
    }

    // Retry a fresh begin() on an interval. A fresh begin() rescans all
    // channels and picks the strongest AP (see setScanMethod above),
    // which also handles the multi-AP case where the driver keeps
    // retrying a dead BSSID.
    if (now - lastReconnectAttemptMillis >= NETWORK_RECONNECT_INTERVAL_MS) {
        lastReconnectAttemptMillis = now;
        Serial.println("Wi-Fi down, retrying connect...");
        WiFi.disconnect();
        connectWiFi(storedConfig.wifi.ssid, storedConfig.wifi.password, true);
    }

    // Last resort: a wedged Wi-Fi driver only recovers with a reboot.
    if (now - disconnectedSinceMillis >= NETWORK_RESTART_AFTER_MS) {
        Serial.println("Wi-Fi down too long, rebooting...");
        Serial.flush();
        ESP.restart();
    }
}

bool Harmonizer::Network::setup(Harmonizer::Config::Network config) {
    #if VERBOSE
    config.printDetails();
#endif

    auto connect = [&] () {
        if (config.isValid()) {
            switch (config.interface) {
                case Harmonizer::Config::Network::Interface::None:
                    break;
                case Harmonizer::Config::Network::Interface::Ethernet:
                    return false; // ethernet isn't supported yet
                case Harmonizer::Config::Network::Interface::WiFi:
                    return connectWiFi(config.wifi.ssid, config.wifi.password);
            }
        }
        Serial.println("Invalid network config.");
        return false;
    };

    auto success = connect();
    storedConfig = config;
    return success;
}

void Harmonizer::Network::loop() {
    switch (storedConfig.interface) {
        case Harmonizer::Config::Network::Interface::None:
            break;
        case Harmonizer::Config::Network::Interface::Ethernet:
            break; // ethernet isn't supported yet
        case Harmonizer::Config::Network::Interface::WiFi:
            loopWiFi();
            break;
    }
}

bool Harmonizer::Network::isConnected() {
    switch (storedConfig.interface) {
        case Harmonizer::Config::Network::Interface::None:
            break;
        case Harmonizer::Config::Network::Interface::Ethernet:
            break; // ethernet isn't supported yet
        case Harmonizer::Config::Network::Interface::WiFi:
            return WiFi.isConnected();
    }
    return false;
}

IPAddress Harmonizer::Network::getIPAddress() {
    switch (storedConfig.interface) {
        case Harmonizer::Config::Network::Interface::None:
            break;
        case Harmonizer::Config::Network::Interface::Ethernet:
            break; // ethernet isn't supported yet
        case Harmonizer::Config::Network::Interface::WiFi:
            return WiFi.localIP();
    }
    return IPAddress();
}

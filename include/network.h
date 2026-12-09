#include <Arduino.h>
#include "config/network.h"

#ifndef NETWORK_H
#define NETWORK_H

namespace Harmonizer::Network {
    bool setup(Harmonizer::Config::Network config);
    void loop();
    bool isConnected();
    IPAddress getIPAddress();
}

#endif
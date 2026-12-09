#include <Arduino.h>
#include "harmonizer/config/network.h"

#ifndef NETWORK_H
#define NETWORK_H

namespace Harmonizer::Network {
    bool setup(Harmonizer::Config::Network config);
    void loop();
    bool isConnected();
    IPAddress getIPAddress();
}

#endif
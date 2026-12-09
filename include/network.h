#include <Arduino.h>
#include "config/network.h"

#ifndef NETWORK_H
#define NETWORK_H

namespace Harmonizer::Network {
    bool connect(Harmonizer::Config::Network config);
    bool isConnected();
    IPAddress getIPAddress();
}

#endif
#include <Arduino.h>
#include "config/network.h"

#ifndef NETWORKING_H
#define NETWORKING_H

namespace Harmonizer::Network {
    bool setup(Harmonizer::Config::Network config);
    void loop();
    bool isConnected();
    IPAddress getIPAddress();
}

#endif
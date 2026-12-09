#include "harmonizer/config/mqtt.h"

#ifndef HOME_ASSISTANT_H
#define HOME_ASSISTANT_H

namespace Harmonizer::HomeAssistant {
    bool setup(const Harmonizer::Config::Mqtt &config);
    void loop();
}

#endif

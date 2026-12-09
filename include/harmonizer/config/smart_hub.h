#include "harmonizer/config/base.h"
#include "harmonizer/smart_hub.h"

#ifndef NETWORK_CONFIG_SMART_HUB_H
#define NETWORK_CONFIG_SMART_HUB_H

namespace Harmonizer::Config {
    struct SmartHub : Base {
        ::Harmonizer::SmartHub::Endpoint endpoint;

        SmartHub();
        void load() override;
        void save() const override;
        bool isValid() const override;
        void printKeyValuePairs() const override;
    };
}

#endif
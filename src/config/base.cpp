#include "harmonizer/config/base.h"

#include <Preferences.h>
#include "nvs_flash.h"
#include "nvs.h"

Harmonizer::Config::Base::Base(const char *domain) : domain(domain) {
    preferences.begin(domain, false);
}

Harmonizer::Config::Base::~Base() {
    preferences.end();
}

void Harmonizer::Config::Base::printDetails() const {
    printKeyValuePair("domain", domain);
    printKeyValuePairs();
    printKeyValuePair("status", isValid() ? "VALID" : "INVALID");
}

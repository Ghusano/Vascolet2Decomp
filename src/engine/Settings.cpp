#include "engine/Settings.h"

namespace bat {

GlobalConfig& GlobalConfig::instance() {
    static GlobalConfig config;
    return config;
}

}  // namespace bat

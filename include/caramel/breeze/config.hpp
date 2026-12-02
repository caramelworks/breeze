#pragma once
// caramel/breeze/config.hpp — Breeze configuration
//
// Published to config/breeze.hpp in the user's project.

#include <string>
#include <vector>

namespace caramel::breeze {

struct BreezeConfig {
    // Stack: "blade", "api" (API-only, no views)
    std::string stack = "blade";

    // Whether to include dark mode support in generated views
    bool dark_mode = false;

    // Output directories (relative to project root)
    std::string controllers_dir = "app/Http/Controllers/Auth";
    std::string views_dir       = "resources/views/auth";
    std::string routes_file     = "routes/auth.cpp";

    // Which features to scaffold
    bool with_login          = true;
    bool with_register       = true;
    bool with_password_reset = true;
    bool with_email_verify   = false;
};

inline BreezeConfig default_config() {
    return {};
}

} // namespace caramel::breeze

#pragma once
// caramel/breeze/service_provider.hpp — BreezeServiceProvider
//
// Registered automatically when the package is installed.
// Registers the breeze:install Artisan command.

#include <caramel/breeze/config.hpp>
#include <caramel/breeze/install_command.hpp>

namespace caramel::breeze {

class BreezeServiceProvider {
public:
    // Called by the application container at boot.
    // Registers breeze commands and config bindings.
    void boot() {
        // In a real app this would register the CLI command:
        //   app.command("breeze:install", BreezeInstallCommand{});
        // For header-only use, the command is invoked directly.
    }

    void register_bindings() {
        // Register default config binding
    }
};

} // namespace caramel::breeze

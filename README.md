# Caramel Breeze

Minimal auth scaffolding for Caramel — C++ port of Laravel Breeze.

## Install

```bash
caramel install breeze
```

## Usage

```bash
caramel breeze:install
```

This scaffolds:

- `routes/auth.cpp` — login, register, logout, password reset routes
- `app/Http/Controllers/Auth/LoginController.hpp`
- `app/Http/Controllers/Auth/RegisterController.hpp`
- `resources/views/auth/login.blade.html`
- `resources/views/auth/register.blade.html`

## Programmatic Use

```cpp
#include <caramel/breeze/breeze.hpp>

caramel::breeze::BreezeConfig config;
config.stack = "blade";           // or "api"
config.with_email_verify = true;  // scaffold email verification

caramel::breeze::BreezeInstallCommand cmd(config);
auto result = cmd.install("/path/to/my-app");

for (const auto& file : result.created_files)
    std::cout << "Created: " << file << "\n";
for (const auto& file : result.skipped_files)
    std::cout << "Skipped (already exists): " << file << "\n";
```

## Available Stubs

Access the raw templates to generate custom scaffolding:

```cpp
#include <caramel/breeze/stubs.hpp>

std::string routes_template = std::string(caramel::breeze::stubs::auth_routes);
```

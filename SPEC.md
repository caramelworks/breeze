# Caramel Breeze

C++ port of Laravel Breeze — minimal auth scaffolding.

## Overview
Breeze generates auth routes, controllers, and views into the user's application.
It's a scaffolding tool (artisan command) rather than a runtime library.

## Components
1. **install_command** — `caramel breeze:install` CLI command
2. **auth_routes** — Generated login/register/logout/password routes
3. **controllers** — Auth controller stubs
4. **views** — Blade templates for auth pages
5. **tests** — Integration tests for install command

## File Structure
```
include/caramel/breeze/
  install_command.hpp
  stubs/                (controller, route, view templates)

tests/breeze.cpp → breeze_unit (or Python integration)
```

#pragma once
// caramel/breeze/breeze.hpp — Caramel Breeze master include
//
// Port of Laravel Breeze — minimal auth scaffolding.
//
// Quick start:
//   #include <caramel/breeze/breeze.hpp>
//
//   // In your CLI setup:
//   caramel::breeze::BreezeInstallCommand cmd;
//   auto result = cmd.install("/path/to/my-app");
//   // result.created_files lists everything that was generated

#include <caramel/breeze/config.hpp>
#include <caramel/breeze/stubs.hpp>
#include <caramel/breeze/auth_routes.hpp>
#include <caramel/breeze/install_command.hpp>
#include <caramel/breeze/service_provider.hpp>

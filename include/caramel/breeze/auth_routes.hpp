#pragma once
// caramel/breeze/auth_routes.hpp — Auth route definitions
//
// Lists the standard Breeze auth routes for documentation and inspection.
// Use stubs::auth_routes for the actual generated C++ code template.

#include <string>
#include <vector>

namespace caramel::breeze {

// A single auth route definition
struct AuthRoute {
    std::string method;      // "GET" or "POST"
    std::string uri;         // e.g. "/login"
    std::string action;      // e.g. "LoginController::show_form"
    std::string middleware;  // e.g. "guest" or "auth"
};

// Returns the standard set of auth routes that Breeze scaffolds.
inline std::vector<AuthRoute> default_auth_routes() {
    return {
        {"GET",  "/login",             "LoginController::show_form",        "guest"},
        {"POST", "/login",             "LoginController::login",            "guest"},
        {"GET",  "/register",          "RegisterController::show_form",     "guest"},
        {"POST", "/register",          "RegisterController::store",         "guest"},
        {"GET",  "/forgot-password",   "PasswordResetController::show_link_form", "guest"},
        {"POST", "/forgot-password",   "PasswordResetController::send_link","guest"},
        {"GET",  "/reset-password/{token}", "PasswordResetController::show_reset_form", "guest"},
        {"POST", "/reset-password",    "PasswordResetController::reset",    "guest"},
        {"POST", "/logout",            "LoginController::logout",           "auth"},
    };
}

// API-only routes (no view routes)
inline std::vector<AuthRoute> api_auth_routes() {
    return {
        {"POST", "/login",          "LoginController::login",    "guest"},
        {"POST", "/register",       "RegisterController::store", "guest"},
        {"POST", "/forgot-password","PasswordResetController::send_link", "guest"},
        {"POST", "/reset-password", "PasswordResetController::reset",     "guest"},
        {"POST", "/logout",         "LoginController::logout",   "auth"},
    };
}

} // namespace caramel::breeze

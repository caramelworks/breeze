// caramel/breeze — unit tests
// Tests: config, stubs, auth_routes, install_command (dry-run + real filesystem)
#include <caramel/breeze/breeze.hpp>

#include <filesystem>
#include <iostream>
#include <string>
#include <algorithm>

namespace fs = std::filesystem;
using namespace caramel::breeze;

static int passed = 0;
static int failed = 0;

static void require(bool cond, const char* msg) {
    if (cond) { ++passed; std::cout << "  PASS: " << msg << "\n"; }
    else       { ++failed; std::cerr << "  FAIL: " << msg << "\n"; }
}

// RAII temp directory
struct TmpDir {
    fs::path root;
    explicit TmpDir(const std::string& name) {
        root = fs::temp_directory_path() / ("caramel_breeze_test_" + name);
        fs::remove_all(root);
        fs::create_directories(root);
    }
    ~TmpDir() { fs::remove_all(root); }
};

// ---------------------------------------------------------------------------
// 1. Config defaults
// ---------------------------------------------------------------------------
static void test_config_defaults() {
    std::cout << "\n[Config defaults]\n";
    BreezeConfig cfg = default_config();
    require(cfg.stack == "blade",          "default stack is blade");
    require(!cfg.dark_mode,               "dark_mode defaults to false");
    require(cfg.with_login,               "with_login defaults to true");
    require(cfg.with_register,            "with_register defaults to true");
    require(cfg.with_password_reset,      "with_password_reset defaults to true");
    require(!cfg.with_email_verify,       "email_verify defaults to false");
    require(!cfg.controllers_dir.empty(), "controllers_dir is set");
    require(!cfg.views_dir.empty(),       "views_dir is set");
    require(!cfg.routes_file.empty(),     "routes_file is set");
}

// ---------------------------------------------------------------------------
// 2. Stubs content
// ---------------------------------------------------------------------------
static void test_stubs_content() {
    std::cout << "\n[Stubs content]\n";

    // auth_routes stub contains route definitions
    std::string routes(stubs::auth_routes);
    require(routes.find("login") != std::string::npos,    "auth_routes has login");
    require(routes.find("logout") != std::string::npos,   "auth_routes has logout");
    require(routes.find("register") != std::string::npos, "auth_routes has register");
    require(routes.find("forgot-password") != std::string::npos,
            "auth_routes has forgot-password");

    // login_controller stub
    std::string lc(stubs::login_controller);
    require(lc.find("LoginController") != std::string::npos, "login_controller stub has class name");
    require(lc.find("show_form") != std::string::npos, "login_controller has show_form");
    require(lc.find("login") != std::string::npos,     "login_controller has login method");
    require(lc.find("logout") != std::string::npos,    "login_controller has logout method");

    // register_controller stub
    std::string rc(stubs::register_controller);
    require(rc.find("RegisterController") != std::string::npos, "register_controller stub has class name");
    require(rc.find("store") != std::string::npos, "register_controller has store method");

    // login view stub
    std::string lv(stubs::login_view);
    require(lv.find("Sign in") != std::string::npos, "login_view has Sign in text");
    require(lv.find("email") != std::string::npos,   "login_view has email field");
    require(lv.find("password") != std::string::npos,"login_view has password field");

    // register view stub
    std::string rv(stubs::register_view);
    require(rv.find("Register") != std::string::npos, "register_view has Register text");
    require(rv.find("name") != std::string::npos,     "register_view has name field");
}

// ---------------------------------------------------------------------------
// 3. Auth routes list
// ---------------------------------------------------------------------------
static void test_auth_routes_list() {
    std::cout << "\n[Auth routes list]\n";
    auto routes = default_auth_routes();
    require(!routes.empty(), "default_auth_routes non-empty");

    bool has_get_login = false, has_post_login = false, has_logout = false;
    bool has_register = false, has_forgot = false, has_reset = false;
    for (const auto& r : routes) {
        if (r.method == "GET"  && r.uri == "/login")            has_get_login = true;
        if (r.method == "POST" && r.uri == "/login")            has_post_login = true;
        if (r.method == "POST" && r.uri == "/logout")           has_logout = true;
        if (r.method == "GET"  && r.uri == "/register")         has_register = true;
        if (r.method == "GET"  && r.uri == "/forgot-password")  has_forgot = true;
        if (r.method == "POST" && r.uri == "/reset-password")   has_reset = true;
    }
    require(has_get_login,  "GET /login route present");
    require(has_post_login, "POST /login route present");
    require(has_logout,     "POST /logout route present");
    require(has_register,   "GET /register route present");
    require(has_forgot,     "GET /forgot-password route present");
    require(has_reset,      "POST /reset-password route present");

    // Check middleware assignments
    for (const auto& r : routes) {
        if (r.uri == "/logout")
            require(r.middleware == "auth", "/logout requires auth middleware");
        if (r.uri == "/login" && r.method == "GET")
            require(r.middleware == "guest", "GET /login requires guest middleware");
    }

    auto api = api_auth_routes();
    require(!api.empty(), "api_auth_routes non-empty");
    bool api_has_get_login = false;
    for (const auto& r : api)
        if (r.method == "GET" && r.uri == "/login") api_has_get_login = true;
    require(!api_has_get_login, "API routes exclude GET /login (view route)");
}

// ---------------------------------------------------------------------------
// 4. BreezeInstallCommand — dry-run
// ---------------------------------------------------------------------------
static void test_install_dry_run() {
    std::cout << "\n[Install command — dry-run]\n";
    TmpDir tmp("dry_run");

    BreezeInstallCommand cmd(default_config());
    auto result = cmd.dry_run(tmp.root.string());

    require(result.success, "dry-run succeeds");
    // No files should exist yet, so all should be in created_files
    require(!result.created_files.empty(), "dry-run lists files to create");
    require(result.skipped_files.empty(),  "dry-run reports no skipped files (dir is empty)");

    // Check that expected paths appear in the list
    bool has_routes = false, has_login_ctrl = false, has_login_view = false;
    for (const auto& f : result.created_files) {
        if (f.find("auth.cpp") != std::string::npos || f.find("auth") != std::string::npos)
            has_routes = true;
        if (f.find("LoginController") != std::string::npos)
            has_login_ctrl = true;
        if (f.find("login.blade") != std::string::npos)
            has_login_view = true;
    }
    require(has_routes,     "dry-run includes routes file");
    require(has_login_ctrl, "dry-run includes LoginController");
    require(has_login_view, "dry-run includes login view");
}

// ---------------------------------------------------------------------------
// 5. BreezeInstallCommand — actual install
// ---------------------------------------------------------------------------
static void test_install_creates_files() {
    std::cout << "\n[Install command — creates files]\n";
    TmpDir tmp("install");

    BreezeInstallCommand cmd(default_config());
    auto result = cmd.install(tmp.root.string());

    require(result.success, "install succeeds");
    require(!result.created_files.empty(), "install created at least one file");

    // Verify files actually exist on disk
    bool all_exist = true;
    for (const auto& f : result.created_files) {
        if (!fs::exists(f)) { all_exist = false; break; }
    }
    require(all_exist, "all created files exist on disk");

    // Routes file content check
    for (const auto& f : result.created_files) {
        if (f.find("auth") != std::string::npos && f.find(".cpp") != std::string::npos) {
            std::ifstream ifs(f);
            std::string content((std::istreambuf_iterator<char>(ifs)),
                                 std::istreambuf_iterator<char>());
            require(content.find("login") != std::string::npos,
                    "routes file contains login route");
        }
    }
}

// ---------------------------------------------------------------------------
// 6. Install command — no overwrite
// ---------------------------------------------------------------------------
static void test_install_no_overwrite() {
    std::cout << "\n[Install command — no overwrite]\n";
    TmpDir tmp("no_overwrite");

    BreezeInstallCommand cmd(default_config());

    // First install
    auto r1 = cmd.install(tmp.root.string());
    require(r1.success, "first install succeeds");
    std::size_t first_count = r1.created_files.size();

    // Second install — all files already exist, should skip them all
    auto r2 = cmd.install(tmp.root.string());
    require(r2.success, "second install succeeds");
    require(r2.created_files.empty(),         "second install creates no new files");
    require(r2.skipped_files.size() == first_count,
            "second install skips all previously created files");
}

// ---------------------------------------------------------------------------
// 7. Install command — API stack skips views
// ---------------------------------------------------------------------------
static void test_install_api_stack() {
    std::cout << "\n[Install command — API stack]\n";
    TmpDir tmp("api_stack");

    BreezeConfig cfg;
    cfg.stack = "api";

    BreezeInstallCommand cmd(cfg);
    auto result = cmd.install(tmp.root.string());

    require(result.success, "API stack install succeeds");

    bool has_view = false;
    for (const auto& f : result.created_files)
        if (f.find(".blade") != std::string::npos) has_view = true;
    require(!has_view, "API stack does not generate view files");
}

// ---------------------------------------------------------------------------
// 8. Install command — selective features
// ---------------------------------------------------------------------------
static void test_install_selective() {
    std::cout << "\n[Install command — selective features]\n";
    TmpDir tmp("selective");

    BreezeConfig cfg;
    cfg.with_login    = true;
    cfg.with_register = false;

    BreezeInstallCommand cmd(cfg);
    auto result = cmd.install(tmp.root.string());

    require(result.success, "selective install succeeds");

    bool has_register_ctrl = false;
    for (const auto& f : result.created_files)
        if (f.find("RegisterController") != std::string::npos)
            has_register_ctrl = true;
    require(!has_register_ctrl, "RegisterController not generated when with_register=false");
}

// ---------------------------------------------------------------------------
// 9. BreezeConfig — custom values
// ---------------------------------------------------------------------------
static void test_custom_config() {
    std::cout << "\n[Custom config]\n";
    BreezeConfig cfg;
    cfg.stack = "api";
    cfg.dark_mode = true;
    cfg.with_email_verify = true;
    cfg.controllers_dir = "src/Auth";

    require(cfg.stack == "api",          "custom stack");
    require(cfg.dark_mode,               "dark_mode enabled");
    require(cfg.with_email_verify,       "email_verify enabled");
    require(cfg.controllers_dir == "src/Auth", "custom controllers_dir");

    BreezeInstallCommand cmd(cfg);
    require(cmd.config().stack == "api", "command uses custom config");
}

// ---------------------------------------------------------------------------
// main
// ---------------------------------------------------------------------------
int main() {
    std::cout << "=== caramel/breeze unit tests ===\n";

    test_config_defaults();
    test_stubs_content();
    test_auth_routes_list();
    test_install_dry_run();
    test_install_creates_files();
    test_install_no_overwrite();
    test_install_api_stack();
    test_install_selective();
    test_custom_config();

    std::cout << "\n=== Results: " << passed << " passed, " << failed << " failed ===\n";
    return failed == 0 ? 0 : 1;
}

#pragma once
// caramel/breeze/install_command.hpp — BreezeInstallCommand
//
// Scaffolds auth files into a Caramel project. Called by `caramel breeze:install`.
//
// Usage:
//   BreezeInstallCommand cmd(config);
//   auto result = cmd.install("/path/to/project");
//   if (result.success) {
//       for (const auto& f : result.created_files) { ... }
//   }

#include <caramel/breeze/config.hpp>
#include <caramel/breeze/stubs.hpp>

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace caramel::breeze {

// ---------------------------------------------------------------------------
// InstallResult — returned by BreezeInstallCommand::install()
// ---------------------------------------------------------------------------
struct InstallResult {
    bool success = true;
    std::string error;
    std::vector<std::string> created_files;  // files written
    std::vector<std::string> skipped_files;  // files that already existed

    void mark_created(const std::string& path) { created_files.push_back(path); }
    void mark_skipped(const std::string& path) { skipped_files.push_back(path); }
};

// ---------------------------------------------------------------------------
// BreezeInstallCommand — the install logic
// ---------------------------------------------------------------------------
class BreezeInstallCommand {
public:
    explicit BreezeInstallCommand(BreezeConfig config = {})
        : config_(std::move(config)) {}

    // Scaffold auth files into the project root.
    // Does NOT overwrite files that already exist (safe to re-run).
    InstallResult install(const std::string& project_root = ".") const {
        namespace fs = std::filesystem;
        InstallResult result;

        const fs::path root(project_root);

        // Write routes
        if (config_.with_login || config_.with_register) {
            write_file(result, root / config_.routes_file,
                       std::string(stubs::auth_routes));
        }

        // Write controllers
        if (config_.with_login) {
            write_file(result,
                       root / config_.controllers_dir / "LoginController.hpp",
                       std::string(stubs::login_controller));
        }
        if (config_.with_register) {
            write_file(result,
                       root / config_.controllers_dir / "RegisterController.hpp",
                       std::string(stubs::register_controller));
        }

        // Write views (Blade stack only)
        if (config_.stack == "blade") {
            if (config_.with_login) {
                write_file(result,
                           root / config_.views_dir / "login.blade.html",
                           std::string(stubs::login_view));
            }
            if (config_.with_register) {
                write_file(result,
                           root / config_.views_dir / "register.blade.html",
                           std::string(stubs::register_view));
            }
        }

        return result;
    }

    // Dry-run: returns what would be created without touching the filesystem.
    InstallResult dry_run(const std::string& project_root = ".") const {
        namespace fs = std::filesystem;
        InstallResult result;
        const fs::path root(project_root);

        auto check = [&](const fs::path& p) {
            if (fs::exists(p)) result.mark_skipped(p.string());
            else               result.mark_created(p.string());
        };

        if (config_.with_login || config_.with_register)
            check(root / config_.routes_file);
        if (config_.with_login)
            check(root / config_.controllers_dir / "LoginController.hpp");
        if (config_.with_register)
            check(root / config_.controllers_dir / "RegisterController.hpp");
        if (config_.stack == "blade") {
            if (config_.with_login)
                check(root / config_.views_dir / "login.blade.html");
            if (config_.with_register)
                check(root / config_.views_dir / "register.blade.html");
        }

        return result;
    }

    const BreezeConfig& config() const { return config_; }

private:
    BreezeConfig config_;

    static void write_file(InstallResult& result,
                           const std::filesystem::path& path,
                           const std::string& content) {
        namespace fs = std::filesystem;

        if (fs::exists(path)) {
            result.mark_skipped(path.string());
            return;
        }

        // Create parent directories
        std::error_code ec;
        fs::create_directories(path.parent_path(), ec);
        if (ec) {
            result.success = false;
            result.error   = "Cannot create directory: " + path.parent_path().string();
            return;
        }

        std::ofstream out(path);
        if (!out) {
            result.success = false;
            result.error   = "Cannot write file: " + path.string();
            return;
        }

        out << content;
        result.mark_created(path.string());
    }
};

} // namespace caramel::breeze

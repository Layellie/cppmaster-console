#pragma once

#include <filesystem>

// Absolute path of the running test program (set by main).
[[nodiscard]] const std::filesystem::path& testExecutablePath();

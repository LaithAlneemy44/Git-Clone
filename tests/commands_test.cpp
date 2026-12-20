#include <gtest/gtest.h>
#include <filesystem>
#include "commands.h"

TEST(Commands, InitSuccessful) {
    std::error_code ec;
    const std::filesystem::path root = std::filesystem::current_path(ec);
    EXPECT_EQ(ec, 0);
    EXPECT_EQ(init(root, std::cout, std::cerr), 0);
    const std::filesystem::path lit_dir = root / ".lit";
    EXPECT_EQ(std::filesystem::exists(lit_dir), true);
    const std::filesystem::path obj_dir = lit_dir / "objects";
    EXPECT_EQ(std::filesystem::exists(obj_dir), true);
    std::filesystem::remove(lit_dir);
    EXPECT_EQ(std::filesystem::exists(lit_dir), false);
}
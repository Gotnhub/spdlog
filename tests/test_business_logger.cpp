// Copyright(c) 2026 spdlog authors. Distributed under the MIT License (http://opensource.org/licenses/MIT)

#include "spdlog/spdlog.h"
#include <fstream>
#include <catch2/catch_test_macros.hpp>

// 测试业务日志功能
TEST_CASE("BusinessLogger", "[business_logger]") {
    // 确保logs目录存在
    std::system("mkdir -p logs");
    
    // 清除之前的日志记录器
    spdlog::business::BusinessLogger::instance().clear_loggers();
    
    // 测试录制屏幕业务
    spdlog::business::BusinessLogger::instance().log(
        spdlog::business::BusinessType::SCREEN_RECORDING,
        spdlog::level::info,
        "开始录制屏幕"
    );
    spdlog::business::BusinessLogger::instance().log(
        spdlog::business::BusinessType::SCREEN_RECORDING,
        spdlog::level::info,
        "录制屏幕中..."
    );
    spdlog::business::BusinessLogger::instance().log(
        spdlog::business::BusinessType::SCREEN_RECORDING,
        spdlog::level::info,
        "结束录制屏幕"
    );
    
    // 测试打开桌面业务
    spdlog::business::BusinessLogger::instance().log(
        spdlog::business::BusinessType::DESKTOP_OPENING,
        spdlog::level::info,
        "打开桌面"
    );
    spdlog::business::BusinessLogger::instance().log(
        spdlog::business::BusinessType::DESKTOP_OPENING,
        spdlog::level::warn,
        "桌面打开失败"
    );
    
    // 测试录制键盘业务
    spdlog::business::BusinessLogger::instance().log(
        spdlog::business::BusinessType::KEYBOARD_RECORDING,
        spdlog::level::info,
        "开始录制键盘"
    );
    spdlog::business::BusinessLogger::instance().log(
        spdlog::business::BusinessType::KEYBOARD_RECORDING,
        spdlog::level::info,
        "录制键盘中..."
    );
    
    // 测试录制声音业务
    spdlog::business::BusinessLogger::instance().log(
        spdlog::business::BusinessType::AUDIO_RECORDING,
        spdlog::level::info,
        "开始录制声音"
    );
    spdlog::business::BusinessLogger::instance().log(
        spdlog::business::BusinessType::AUDIO_RECORDING,
        spdlog::level::err,
        "录制声音失败"
    );
    
    // 验证日志文件是否存在
    REQUIRE(std::ifstream("logs/screen_recording.txt").good());
    REQUIRE(std::ifstream("logs/desktop_opening.txt").good());
    REQUIRE(std::ifstream("logs/keyboard_recording.txt").good());
    REQUIRE(std::ifstream("logs/audio_recording.txt").good());
    
    // 清理测试文件
    std::system("rm -f logs/*.txt");
}

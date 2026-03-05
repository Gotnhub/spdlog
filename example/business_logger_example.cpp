// Copyright(c) 2026 spdlog authors. Distributed under the MIT License (http://opensource.org/licenses/MIT)

#include "spdlog/spdlog.h"
#include <iostream>

int main() {
    try {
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
        
        spdlog::info("所有业务日志记录完成");
    } catch (const spdlog::spdlog_ex& ex) {
        std::cout << "日志初始化失败: " << ex.what() << std::endl;
    }
    
    return 0;
}

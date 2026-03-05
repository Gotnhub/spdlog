#include "spdlog/business_logger.h"
#include "includes.h"
#include <fstream>

// 检查文件是否存在
bool file_exists(const std::string& filename) {
    std::ifstream file(filename);
    return file.good();
}

TEST_CASE("business_logger", "[business_logger]") {
    // 创建BusinessLogger实例
    spdlog::BusinessLogger logger;
    
    // 测试写入不同业务的日志
    logger.info(spdlog::BusinessType::SCREEN_RECORD, "测试屏幕录制");
    logger.info(spdlog::BusinessType::DESKTOP_OPEN, "测试打开桌面");
    logger.info(spdlog::BusinessType::KEYBOARD_RECORD, "测试录制键盘");
    logger.info(spdlog::BusinessType::AUDIO_RECORD, "测试录制声音");
    
    // 测试写入不同级别的日志
    logger.error(spdlog::BusinessType::SCREEN_RECORD, "测试错误");
    logger.warn(spdlog::BusinessType::DESKTOP_OPEN, "测试警告");
    logger.debug(spdlog::BusinessType::KEYBOARD_RECORD, "测试调试");
    logger.critical(spdlog::BusinessType::AUDIO_RECORD, "测试严重错误");
    
    // 测试日志文件是否生成
    REQUIRE(file_exists("logs/screen_record.log"));
    REQUIRE(file_exists("logs/desktop_open.log"));
    REQUIRE(file_exists("logs/keyboard_record.log"));
    REQUIRE(file_exists("logs/audio_record.log"));
}
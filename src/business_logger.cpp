// Copyright(c) 2026 spdlog authors. Distributed under the MIT License (http://opensource.org/licenses/MIT)

#include "spdlog/business_logger.h"

namespace spdlog {
namespace business {

// 获取业务日志管理器实例
BusinessLogger& BusinessLogger::instance() {
    static BusinessLogger instance;
    return instance;
}

// 获取指定业务的日志记录器
std::shared_ptr<spdlog::logger> BusinessLogger::get_logger(BusinessType business_type) {
    auto it = loggers_.find(business_type);
    if (it != loggers_.end()) {
        return it->second;
    }
    
    // 如果日志记录器不存在，则创建一个
    auto logger = create_logger(business_type);
    loggers_[business_type] = logger;
    return logger;
}

// 记录日志到指定业务
void BusinessLogger::log(BusinessType business_type, spdlog::level::level_enum level, const std::string& message) {
    auto logger = get_logger(business_type);
    switch (level) {
        case spdlog::level::trace:
            logger->trace(message);
            break;
        case spdlog::level::debug:
            logger->debug(message);
            break;
        case spdlog::level::info:
            logger->info(message);
            break;
        case spdlog::level::warn:
            logger->warn(message);
            break;
        case spdlog::level::err:
            logger->error(message);
            break;
        case spdlog::level::critical:
            logger->critical(message);
            break;
        default:
            logger->info(message);
            break;
    }
}

// 清除所有日志记录器
void BusinessLogger::clear_loggers() {
    loggers_.clear();
}

// 创建日志记录器
std::shared_ptr<spdlog::logger> BusinessLogger::create_logger(BusinessType business_type) {
    std::string logger_name, file_name;
    
    // 根据业务类型设置日志记录器名称和文件名
    switch (business_type) {
        case BusinessType::SCREEN_RECORDING:
            logger_name = "screen_recording";
            file_name = "logs/screen_recording.txt";
            break;
        case BusinessType::DESKTOP_OPENING:
            logger_name = "desktop_opening";
            file_name = "logs/desktop_opening.txt";
            break;
        case BusinessType::KEYBOARD_RECORDING:
            logger_name = "keyboard_recording";
            file_name = "logs/keyboard_recording.txt";
            break;
        case BusinessType::AUDIO_RECORDING:
            logger_name = "audio_recording";
            file_name = "logs/audio_recording.txt";
            break;
        default:
            logger_name = "unknown_business";
            file_name = "logs/unknown_business.txt";
            break;
    }
    
    // 每个日志文件最大30MB
    const size_t max_file_size = 1024 * 1024 * 30; // 30MB
    // 最多保留3个日志文件
    const size_t max_files = 3;
    
    // 创建旋转日志记录器
    return spdlog::rotating_logger_mt(logger_name, file_name, max_file_size, max_files);
}

} // namespace business
} // namespace spdlog

// Copyright(c) 2015-present, Gabi Melman & spdlog contributors.
// Distributed under the MIT License (http://opensource.org/licenses/MIT)

#pragma once

#include <spdlog/spdlog.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <unordered_map>
#include <string>
#include <iostream>

namespace spdlog {

// 业务类型枚举
enum class BusinessType {
    SCREEN_RECORD,  // 录制屏幕
    DESKTOP_OPEN,   // 打开桌面
    KEYBOARD_RECORD, // 录制键盘
    AUDIO_RECORD    // 录制声音
};

}

// 为BusinessType枚举类型提供哈希函数
namespace std {
    template<>
    struct hash<spdlog::BusinessType> {
        std::size_t operator()(const spdlog::BusinessType& type) const {
            return static_cast<std::size_t>(type);
        }
    };
}

namespace spdlog {

class BusinessLogger {
private:
    static constexpr size_t MAX_FILE_SIZE = 30 * 1024 * 1024; // 30M
    static constexpr size_t MAX_FILES = 3; // 最多保留3个文件
    
    std::unordered_map<BusinessType, std::shared_ptr<logger>> loggers_;
    
    // 获取业务类型对应的文件名
    static std::string get_business_filename(BusinessType type) {
        // 使用相对路径，确保代码可以在不同环境中使用
        std::string base_path = "logs/";
        switch (type) {
            case BusinessType::SCREEN_RECORD:
                return base_path + "screen_record.log";
            case BusinessType::DESKTOP_OPEN:
                return base_path + "desktop_open.log";
            case BusinessType::KEYBOARD_RECORD:
                return base_path + "keyboard_record.log";
            case BusinessType::AUDIO_RECORD:
                return base_path + "audio_record.log";
            default:
                return base_path + "unknown.log";
        }
    }
    
    // 获取业务类型对应的logger名称
    static std::string get_business_logger_name(BusinessType type) {
        switch (type) {
            case BusinessType::SCREEN_RECORD:
                return "screen_record_logger";
            case BusinessType::DESKTOP_OPEN:
                return "desktop_open_logger";
            case BusinessType::KEYBOARD_RECORD:
                return "keyboard_record_logger";
            case BusinessType::AUDIO_RECORD:
                return "audio_record_logger";
            default:
                return "unknown_logger";
        }
    }
    
public:
    BusinessLogger() {
        // 为每种业务类型创建logger
        for (int i = 0; i < static_cast<int>(BusinessType::AUDIO_RECORD) + 1; i++) {
            BusinessType type = static_cast<BusinessType>(i);
            std::string logger_name = get_business_logger_name(type);
            std::string filename = get_business_filename(type);
            
            try {
                // 设置rotate_on_open为true，确保日志文件在创建logger时立即生成
                auto logger = rotating_logger_mt(logger_name, filename, MAX_FILE_SIZE, MAX_FILES, true);
                // 设置日志级别为info，确保info及以上级别的日志能够被记录
                logger->set_level(level::info);
                loggers_[type] = logger;
            } catch (const spdlog::spdlog_ex &ex) {
                // 如果创建logger失败，打印错误信息
                std::cerr << "BusinessLogger: Failed to create logger for " << logger_name << ": " << ex.what() << std::endl;
            }
        }
    }
    
    // 写入日志
    void log(BusinessType type, level::level_enum level, const std::string &msg) {
        auto it = loggers_.find(type);
        if (it != loggers_.end()) {
            it->second->log(level, msg);
        }
    }
    
    // 写入info级别的日志
    void info(BusinessType type, const std::string &msg) {
        log(type, level::info, msg);
    }
    
    // 写入error级别的日志
    void error(BusinessType type, const std::string &msg) {
        log(type, level::err, msg);
    }
    
    // 写入warn级别的日志
    void warn(BusinessType type, const std::string &msg) {
        log(type, level::warn, msg);
    }
    
    // 写入debug级别的日志
    void debug(BusinessType type, const std::string &msg) {
        log(type, level::debug, msg);
    }
    
    // 写入critical级别的日志
    void critical(BusinessType type, const std::string &msg) {
        log(type, level::critical, msg);
    }
};

} // namespace spdlog
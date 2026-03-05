// Copyright(c) 2026 spdlog authors. Distributed under the MIT License (http://opensource.org/licenses/MIT)

#pragma once

#include "spdlog/spdlog.h"
#include "spdlog/sinks/rotating_file_sink.h"
#include <unordered_map>
#include <string>

namespace spdlog {
namespace business {

// 业务类型枚举
enum class BusinessType {
    SCREEN_RECORDING,  // 录制屏幕
    DESKTOP_OPENING,   // 打开桌面
    KEYBOARD_RECORDING, // 录制键盘
    AUDIO_RECORDING    // 录制声音
};

// 业务日志管理器类
class BusinessLogger {
public:
    // 获取业务日志管理器实例
    static BusinessLogger& instance();
    
    // 获取指定业务的日志记录器
    std::shared_ptr<spdlog::logger> get_logger(BusinessType business_type);
    
    // 记录日志到指定业务
    void log(BusinessType business_type, spdlog::level::level_enum level, const std::string& message);
    
    // 清除所有日志记录器
    void clear_loggers();
    
private:
    // 日志记录器映射
    std::unordered_map<BusinessType, std::shared_ptr<spdlog::logger>> loggers_;
    
    // 构造函数
    BusinessLogger() = default;
    
    // 析构函数
    ~BusinessLogger() = default;
    
    // 禁止拷贝构造和赋值
    BusinessLogger(const BusinessLogger&) = delete;
    BusinessLogger& operator=(const BusinessLogger&) = delete;
    
    // 创建日志记录器
    std::shared_ptr<spdlog::logger> create_logger(BusinessType business_type);
};

} // namespace business
} // namespace spdlog

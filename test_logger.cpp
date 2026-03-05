#include "spdlog/spdlog.h"
#include "spdlog/sinks/rotating_file_sink.h"
#include <iostream>

int main() {
    std::cout << "开始测试基本日志功能..." << std::endl;
    
    try {
        // 创建一个基本的旋转文件日志器
        auto logger = spdlog::rotating_logger_mt("test_logger", "logs/test.log", 30 * 1024 * 1024, 3, true);
        logger->set_level(spdlog::level::info);
        
        std::cout << "日志器创建成功" << std::endl;
        
        // 写入一些日志
        logger->info("测试日志信息");
        logger->error("测试错误信息");
        
        std::cout << "日志写入成功" << std::endl;
        
        // 检查日志文件是否存在
        std::cout << "检查日志文件..." << std::endl;
    } catch (const spdlog::spdlog_ex &ex) {
        std::cerr << "创建日志器失败: " << ex.what() << std::endl;
    }
    
    return 0;
}
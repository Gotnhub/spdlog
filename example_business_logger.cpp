// 多业务日志系统使用示例
// 演示如何根据不同业务逻辑生成不同的日志文件

#include <spdlog/spdlog.h>
#include <spdlog/sinks/business_rotating_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <iostream>
#include <thread>
#include <chrono>
#include <sstream>

using namespace spdlog;
using namespace spdlog::sinks;

// 辅助函数: 将线程ID转换为字符串
std::string thread_id_to_string(const std::thread::id& id) {
    std::ostringstream oss;
    oss << id;
    return oss.str();
}

// 示例1: 基本用法 - 使用业务标记前缀
void example_basic_usage() {
    std::cout << "\n=== 示例1: 基本用法 - 使用业务标记前缀 ===" << std::endl;
    
    // 创建日志目录
    std::system("mkdir -p logs");
    
    // 创建多业务日志记录器
    auto logger = create_business_logger("business_logger", "logs");
    
    // 通过消息前缀指定业务类型
    logger->info("[screen] 开始录制屏幕 - 分辨率: 1920x1080");
    logger->info("[screen] 屏幕录制进行中...");
    logger->info("[desktop] 打开桌面 - 用户: admin");
    logger->info("[keyboard] 录制键盘输入 - 设备: USB Keyboard");
    logger->info("[sound] 录制声音 - 采样率: 44100Hz");
    logger->info("[screen] 屏幕录制完成");
    
    std::cout << "日志已写入 logs/ 目录下的各个业务日志文件" << std::endl;
}

// 示例2: 使用多个独立的logger
void example_multiple_loggers() {
    std::cout << "\n=== 示例2: 使用多个独立的logger ===" << std::endl;
    
    std::system("mkdir -p logs");
    
    // 为每个业务创建独立的logger
    auto screen_logger = rotating_logger_mt("screen", "logs/screen.log", 30 * 1024 * 1024, 3);
    auto desktop_logger = rotating_logger_mt("desktop", "logs/desktop.log", 30 * 1024 * 1024, 3);
    auto keyboard_logger = rotating_logger_mt("keyboard", "logs/keyboard.log", 30 * 1024 * 1024, 3);
    auto sound_logger = rotating_logger_mt("sound", "logs/sound.log", 30 * 1024 * 1024, 3);
    
    // 设置日志级别
    screen_logger->set_level(level::debug);
    desktop_logger->set_level(level::info);
    keyboard_logger->set_level(level::warn);
    sound_logger->set_level(level::info);
    
    // 记录日志
    screen_logger->info("屏幕录制服务启动");
    screen_logger->debug("初始化编码器: H.264");
    
    desktop_logger->info("桌面管理服务启动");
    desktop_logger->info("当前桌面会话数: 5");
    
    keyboard_logger->warn("键盘设备未找到");
    
    sound_logger->info("音频录制服务启动");
    sound_logger->info("音频输入设备: 麦克风");
    
    std::cout << "各业务日志已写入对应文件" << std::endl;
}

// 示例3: 同时使用控制台和文件输出
void example_console_and_file() {
    std::cout << "\n=== 示例3: 同时使用控制台和文件输出 ===" << std::endl;
    
    std::system("mkdir -p logs");
    
    // 创建控制台sink
    auto console_sink = std::make_shared<stdout_color_sink_mt>();
    console_sink->set_level(level::info);
    
    // 创建业务日志sink
    auto business_sink = std::make_shared<business_rotating_sink_mt>("logs", 30 * 1024 * 1024, 3, true);
    
    // 创建logger并添加两个sink
    std::vector<sink_ptr> sinks {console_sink, business_sink};
    auto multi_logger = std::make_shared<logger>("multi_sink_logger", sinks.begin(), sinks.end());
    multi_logger->set_level(level::debug);
    register_logger(multi_logger);
    
    // 记录日志 - 会同时输出到控制台和对应的业务日志文件
    multi_logger->info("[screen] 屏幕录制开始");
    multi_logger->info("[desktop] 桌面连接建立");
    multi_logger->warn("[keyboard] 键盘缓冲区已满");
    multi_logger->error("[sound] 音频设备初始化失败");
    
    std::cout << "日志同时输出到控制台和业务日志文件" << std::endl;
}

// 示例4: 自定义业务解析器
void example_custom_parser() {
    std::cout << "\n=== 示例4: 自定义业务解析器 ===" << std::endl;
    
    std::system("mkdir -p logs");
    
    // 创建业务日志sink
    auto business_sink = std::make_shared<business_rotating_sink_mt>("logs", 30 * 1024 * 1024, 3, false);
    
    // 设置自定义业务解析器
    business_sink->set_business_parser([](const std::string& msg) -> BusinessType {
        // 自定义解析逻辑: 查找特定的业务标识
        if (msg.find("SCR:") == 0) return BusinessType::ScreenRecord;
        if (msg.find("DSK:") == 0) return BusinessType::DesktopOpen;
        if (msg.find("KBD:") == 0) return BusinessType::KeyboardRecord;
        if (msg.find("SND:") == 0) return BusinessType::SoundRecord;
        return BusinessType::Unknown;
    });
    
    auto custom_logger = std::make_shared<logger>("custom_parser_logger", business_sink);
    register_logger(custom_logger);
    
    // 使用自定义前缀记录日志
    custom_logger->info("SCR: 屏幕捕获帧 #1234");
    custom_logger->info("DSK: 桌面窗口激活");
    custom_logger->info("KBD: 按键事件 - KeyCode: 65");
    custom_logger->info("SND: 音频帧捕获");
    custom_logger->info("普通消息,无业务标识");
    
    std::cout << "使用自定义解析器,日志已分类写入" << std::endl;
}

// 示例5: 日志轮转测试
void example_log_rotation() {
    std::cout << "\n=== 示例5: 日志轮转测试 ===" << std::endl;
    
    std::system("mkdir -p logs");
    
    // 创建logger,设置较小的文件大小以便测试轮转(100KB)
    auto logger = create_business_logger("rotation_logger", "logs", 100 * 1024, 3);
    
    std::cout << "正在生成大量日志以触发轮转..." << std::endl;
    
    // 生成大量日志以触发轮转
    for (int i = 0; i < 1000; ++i) {
        logger->info("[screen] 屏幕录制日志条目 #{}, 这是用于测试日志轮转功能的测试数据", i);
        logger->info("[keyboard] 键盘录制日志条目 #{}, 这是用于测试日志轮转功能的测试数据", i);
        
        if (i % 100 == 0) {
            std::cout << "已生成 " << i << " 条日志..." << std::endl;
        }
    }
    
    std::cout << "日志轮转完成,检查 logs/ 目录下的文件:" << std::endl;
    std::cout << "  - screen_record.log (当前)" << std::endl;
    std::cout << "  - screen_record.1.log (轮转1)" << std::endl;
    std::cout << "  - screen_record.2.log (轮转2)" << std::endl;
}

// 示例6: 多线程环境下的使用
void example_multithreaded() {
    std::cout << "\n=== 示例6: 多线程环境下的使用 ===" << std::endl;
    
    std::system("mkdir -p logs");
    
    auto logger = create_business_logger("mt_logger", "logs");
    logger->set_level(level::debug);
    
    std::vector<std::thread> threads;
    
    // 创建多个线程,每个线程模拟不同的业务
    auto screen_worker = [&logger]() {
        for (int i = 0; i < 100; ++i) {
            logger->debug("[screen] 线程 {} 屏幕帧 #{}", thread_id_to_string(std::this_thread::get_id()), i);
        }
    };
    
    auto keyboard_worker = [&logger]() {
        for (int i = 0; i < 100; ++i) {
            logger->debug("[keyboard] 线程 {} 键盘事件 #{}", thread_id_to_string(std::this_thread::get_id()), i);
        }
    };
    
    auto sound_worker = [&logger]() {
        for (int i = 0; i < 100; ++i) {
            logger->debug("[sound] 线程 {} 音频采样 #{}", thread_id_to_string(std::this_thread::get_id()), i);
        }
    };
    
    // 启动多个线程
    for (int i = 0; i < 3; ++i) {
        threads.emplace_back(screen_worker);
        threads.emplace_back(keyboard_worker);
        threads.emplace_back(sound_worker);
    }
    
    // 等待所有线程完成
    for (auto& t : threads) {
        t.join();
    }
    
    std::cout << "多线程日志记录完成" << std::endl;
}

// 示例7: 实际应用场景 - 监控系统
void example_monitoring_system() {
    std::cout << "\n=== 示例7: 实际应用场景 - 监控系统 ===" << std::endl;
    
    std::system("mkdir -p logs");
    
    // 创建业务日志记录器
    auto logger = create_business_logger("monitor_logger", "logs");
    
    // 模拟监控系统的各种事件
    logger->info("[screen] 监控系统启动 - 版本 1.0.0");
    logger->info("[screen] 初始化屏幕捕获模块 - 显示器: 2个");
    logger->info("[desktop] 初始化桌面管理模块 - 最大会话数: 10");
    logger->info("[keyboard] 初始化键盘记录模块 - 监听设备: /dev/input/event0");
    logger->info("[sound] 初始化音频捕获模块 - 采样率: 44100Hz, 通道: 2");
    
    // 模拟运行时事件
    logger->info("[screen] 开始录制 - 会话ID: scr_001");
    logger->info("[desktop] 用户登录 - 用户名: admin, 会话ID: dsk_001");
    logger->warn("[keyboard] 键盘设备断开连接,尝试重连...");
    logger->info("[keyboard] 键盘设备重新连接成功");
    logger->error("[sound] 音频缓冲区溢出 - 丢弃 1024 个采样");
    logger->info("[screen] 屏幕录制完成 - 会话ID: scr_001, 时长: 300秒");
    logger->info("[desktop] 用户注销 - 用户名: admin, 会话ID: dsk_001");
    
    std::cout << "监控系统日志已记录" << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "  多业务日志系统使用示例" << std::endl;
    std::cout << "========================================" << std::endl;
    
    try {
        // 运行各个示例
        example_basic_usage();
        example_multiple_loggers();
        example_console_and_file();
        example_custom_parser();
        // example_log_rotation();  // 注释掉,因为生成大量日志较慢
        example_multithreaded();
        example_monitoring_system();
        
        std::cout << "\n========================================" << std::endl;
        std::cout << "  所有示例运行完成!" << std::endl;
        std::cout << "  请查看 logs/ 目录下的日志文件" << std::endl;
        std::cout << "========================================" << std::endl;
        
    } catch (const spdlog::spdlog_ex& ex) {
        std::cerr << "日志系统错误: " << ex.what() << std::endl;
        return 1;
    } catch (const std::exception& ex) {
        std::cerr << "错误: " << ex.what() << std::endl;
        return 1;
    }
    
    return 0;
}

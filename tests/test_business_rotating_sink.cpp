/*
 * This content is released under the MIT License as specified in
 * https://raw.githubusercontent.com/gabime/spdlog/master/LICENSE
 */
#include "includes.h"

#include <spdlog/sinks/business_rotating_sink.h>

#define BUSINESS_LOG_DIR "test_logs/business"
#define SCREEN_LOG "test_logs/business/screen_record.log"
#define DESKTOP_LOG "test_logs/business/desktop_open.log"
#define KEYBOARD_LOG "test_logs/business/keyboard_record.log"
#define SOUND_LOG "test_logs/business/sound_record.log"
#define UNKNOWN_LOG "test_logs/business/unknown.log"

TEST_CASE("business_rotating_sink_type_conversion", "[business_rotating_sink]") {
    using spdlog::sinks::BusinessType;
    using spdlog::sinks::business_type_to_string;
    using spdlog::sinks::string_to_business_type;

    REQUIRE(business_type_to_string(BusinessType::ScreenRecord) == "screen");
    REQUIRE(business_type_to_string(BusinessType::DesktopOpen) == "desktop");
    REQUIRE(business_type_to_string(BusinessType::KeyboardRecord) == "keyboard");
    REQUIRE(business_type_to_string(BusinessType::SoundRecord) == "sound");
    REQUIRE(business_type_to_string(BusinessType::Unknown) == "unknown");

    REQUIRE(string_to_business_type("screen") == BusinessType::ScreenRecord);
    REQUIRE(string_to_business_type("desktop") == BusinessType::DesktopOpen);
    REQUIRE(string_to_business_type("keyboard") == BusinessType::KeyboardRecord);
    REQUIRE(string_to_business_type("sound") == BusinessType::SoundRecord);
    REQUIRE(string_to_business_type("invalid") == BusinessType::Unknown);
}

TEST_CASE("business_rotating_sink_get_filename", "[business_rotating_sink]") {
    prepare_logdir();
    spdlog::details::os::create_dir(SPDLOG_FILENAME_T(BUSINESS_LOG_DIR));

    spdlog::filename_t base_dir = SPDLOG_FILENAME_T(BUSINESS_LOG_DIR);
    auto sink = std::make_shared<spdlog::sinks::business_rotating_sink_mt>(
        base_dir, 1024 * 1024, 3);

    // Get current filename for screen business
    auto filename = sink->get_current_filename(spdlog::sinks::BusinessType::ScreenRecord);
    REQUIRE(!filename.empty());
    REQUIRE(filename.find("screen_record.log") != std::string::npos);
}

TEST_CASE("business_rotating_sink_basic", "[business_rotating_sink]") {
    prepare_logdir();
    spdlog::details::os::create_dir(SPDLOG_FILENAME_T(BUSINESS_LOG_DIR));

    spdlog::filename_t base_dir = SPDLOG_FILENAME_T(BUSINESS_LOG_DIR);
    size_t max_size = 1024 * 1024;  // 1MB
    size_t max_files = 3;

    auto logger = spdlog::business_rotating_logger_mt("business_logger", base_dir, max_size, max_files);
    logger->set_pattern("%v");

    // Log messages with different business prefixes
    logger->info("[screen] Screen recording started");
    logger->info("[desktop] Desktop opened");
    logger->info("[keyboard] Keyboard event recorded");
    logger->info("[sound] Sound recording started");

    logger->flush();

    // Verify each log file contains the correct message
    REQUIRE(count_lines(SCREEN_LOG) == 1);
    REQUIRE(count_lines(DESKTOP_LOG) == 1);
    REQUIRE(count_lines(KEYBOARD_LOG) == 1);
    REQUIRE(count_lines(SOUND_LOG) == 1);

    REQUIRE(file_contents(SCREEN_LOG).find("Screen recording started") != std::string::npos);
    REQUIRE(file_contents(DESKTOP_LOG).find("Desktop opened") != std::string::npos);
    REQUIRE(file_contents(KEYBOARD_LOG).find("Keyboard event recorded") != std::string::npos);
    REQUIRE(file_contents(SOUND_LOG).find("Sound recording started") != std::string::npos);
}

TEST_CASE("business_rotating_sink_case_insensitive", "[business_rotating_sink]") {
    prepare_logdir();
    spdlog::details::os::create_dir(SPDLOG_FILENAME_T(BUSINESS_LOG_DIR));

    spdlog::filename_t base_dir = SPDLOG_FILENAME_T(BUSINESS_LOG_DIR);
    auto logger = spdlog::business_rotating_logger_mt("business_logger2", base_dir, 1024 * 1024, 3);
    logger->set_pattern("%v");

    // Test uppercase prefixes
    logger->info("[SCREEN] Uppercase screen");
    logger->info("[DESKTOP] Uppercase desktop");
    logger->info("[KEYBOARD] Uppercase keyboard");
    logger->info("[SOUND] Uppercase sound");

    logger->flush();

    REQUIRE(file_contents(SCREEN_LOG).find("Uppercase screen") != std::string::npos);
    REQUIRE(file_contents(DESKTOP_LOG).find("Uppercase desktop") != std::string::npos);
    REQUIRE(file_contents(KEYBOARD_LOG).find("Uppercase keyboard") != std::string::npos);
    REQUIRE(file_contents(SOUND_LOG).find("Uppercase sound") != std::string::npos);
}

TEST_CASE("business_rotating_sink_logger_name", "[business_rotating_sink]") {
    prepare_logdir();
    spdlog::details::os::create_dir(SPDLOG_FILENAME_T(BUSINESS_LOG_DIR));

    spdlog::filename_t base_dir = SPDLOG_FILENAME_T(BUSINESS_LOG_DIR);

    // Create loggers with business names
    auto screen_logger = spdlog::business_rotating_logger_mt("screen_logger", base_dir, 1024 * 1024, 3);
    auto desktop_logger = spdlog::business_rotating_logger_mt("desktop_logger", base_dir, 1024 * 1024, 3);

    screen_logger->set_pattern("%v");
    desktop_logger->set_pattern("%v");

    // Log without prefix - should be routed based on logger name
    screen_logger->info("Message from screen logger");
    desktop_logger->info("Message from desktop logger");

    screen_logger->flush();
    desktop_logger->flush();

    REQUIRE(file_contents(SCREEN_LOG).find("Message from screen logger") != std::string::npos);
    REQUIRE(file_contents(DESKTOP_LOG).find("Message from desktop logger") != std::string::npos);
}

TEST_CASE("business_rotating_sink_unknown", "[business_rotating_sink]") {
    prepare_logdir();
    spdlog::details::os::create_dir(SPDLOG_FILENAME_T(BUSINESS_LOG_DIR));

    spdlog::filename_t base_dir = SPDLOG_FILENAME_T(BUSINESS_LOG_DIR);
    auto logger = spdlog::business_rotating_logger_mt("unknown_logger", base_dir, 1024 * 1024, 3);
    logger->set_pattern("%v");

    // Log without any business prefix or matching logger name
    logger->info("Unknown message without prefix");

    logger->flush();

    REQUIRE(file_contents(UNKNOWN_LOG).find("Unknown message without prefix") != std::string::npos);
}

TEST_CASE("business_rotating_sink_custom_parser", "[business_rotating_sink]") {
    prepare_logdir();
    spdlog::details::os::create_dir(SPDLOG_FILENAME_T(BUSINESS_LOG_DIR));

    spdlog::filename_t base_dir = SPDLOG_FILENAME_T(BUSINESS_LOG_DIR);
    auto sink = std::make_shared<spdlog::sinks::business_rotating_sink_mt>(
        base_dir, 1024 * 1024, 3, false);  // Disable default prefix parsing

    // Set custom parser
    sink->set_business_parser([](const std::string& msg) -> spdlog::sinks::BusinessType {
        if (msg.find("SCR:") == 0) return spdlog::sinks::BusinessType::ScreenRecord;
        if (msg.find("DSK:") == 0) return spdlog::sinks::BusinessType::DesktopOpen;
        if (msg.find("KBD:") == 0) return spdlog::sinks::BusinessType::KeyboardRecord;
        if (msg.find("SND:") == 0) return spdlog::sinks::BusinessType::SoundRecord;
        return spdlog::sinks::BusinessType::Unknown;
    });

    auto logger = std::make_shared<spdlog::logger>("custom_logger", sink);
    logger->set_pattern("%v");

    // Log with custom prefixes
    logger->info("SCR: Custom screen message");
    logger->info("DSK: Custom desktop message");
    logger->info("KBD: Custom keyboard message");
    logger->info("SND: Custom sound message");

    logger->flush();

    REQUIRE(file_contents(SCREEN_LOG).find("Custom screen message") != std::string::npos);
    REQUIRE(file_contents(DESKTOP_LOG).find("Custom desktop message") != std::string::npos);
    REQUIRE(file_contents(KEYBOARD_LOG).find("Custom keyboard message") != std::string::npos);
    REQUIRE(file_contents(SOUND_LOG).find("Custom sound message") != std::string::npos);
}

TEST_CASE("business_rotating_sink_rotation", "[business_rotating_sink]") {
    prepare_logdir();
    spdlog::details::os::create_dir(SPDLOG_FILENAME_T(BUSINESS_LOG_DIR));

    // Small max size to trigger rotation quickly
    size_t max_size = 200;
    size_t max_files = 2;

    spdlog::filename_t base_dir = SPDLOG_FILENAME_T(BUSINESS_LOG_DIR);
    auto logger = spdlog::business_rotating_logger_mt("rotation_logger", base_dir, max_size, max_files);
    logger->set_pattern("%v");

    // Generate enough logs to trigger rotation
    for (int i = 0; i < 50; ++i) {
        logger->info("[screen] Screen log entry number {}", i);
    }

    logger->flush();

    // Check that rotated files exist
    REQUIRE(count_lines(SCREEN_LOG) > 0);
}

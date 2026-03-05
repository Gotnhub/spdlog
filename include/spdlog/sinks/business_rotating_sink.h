// Copyright(c) 2015-present, Gabi Melman & spdlog contributors.
// Distributed under the MIT License (http://opensource.org/licenses/MIT)

#pragma once

#include <spdlog/details/file_helper.h>
#include <spdlog/details/null_mutex.h>
#include <spdlog/details/synchronous_factory.h>
#include <spdlog/sinks/base_sink.h>
#include <spdlog/sinks/rotating_file_sink.h>

#include <mutex>
#include <string>
#include <unordered_map>
#include <functional>

namespace spdlog {
namespace sinks {

// Business type enumeration
enum class BusinessType {
    ScreenRecord,   // Screen recording
    DesktopOpen,    // Desktop open
    KeyboardRecord, // Keyboard recording
    SoundRecord,    // Sound recording
    Unknown         // Unknown business
};

// Hash function for BusinessType
struct BusinessTypeHash {
    std::size_t operator()(const BusinessType& type) const {
        return std::hash<int>()(static_cast<int>(type));
    }
};

// Convert BusinessType to string
inline std::string business_type_to_string(BusinessType type) {
    switch (type) {
        case BusinessType::ScreenRecord:   return "screen";
        case BusinessType::DesktopOpen:    return "desktop";
        case BusinessType::KeyboardRecord: return "keyboard";
        case BusinessType::SoundRecord:    return "sound";
        default:                           return "unknown";
    }
}

// Convert string to BusinessType
inline BusinessType string_to_business_type(const std::string& str) {
    if (str == "screen")    return BusinessType::ScreenRecord;
    if (str == "desktop")   return BusinessType::DesktopOpen;
    if (str == "keyboard")  return BusinessType::KeyboardRecord;
    if (str == "sound")     return BusinessType::SoundRecord;
    return BusinessType::Unknown;
}

//
// Business rotating file sink
// Distributes log messages to different files based on business type
// Each business type has its own rotating file sink
//
template <typename Mutex>
class business_rotating_sink final : public base_sink<Mutex> {
public:
    business_rotating_sink(filename_t base_dir,
                           std::size_t max_size,
                           std::size_t max_files,
                           bool use_msg_prefix = true,
                           const file_event_handlers &event_handlers = {});

    // Set custom file mapping for a business type
    void set_business_file_mapping(BusinessType type, const filename_t& filename);

    // Get current filename for a business type
    filename_t get_current_filename(BusinessType type);

    // Manually trigger rotation for a business type
    void rotate_now(BusinessType type);

    // Set custom business parser function
    void set_business_parser(std::function<BusinessType(const std::string&)> parser);

protected:
    void sink_it_(const details::log_msg &msg) override;
    void flush_() override;

private:
    void init_business_paths_();
    void init_sinks_(const file_event_handlers &event_handlers);
    void create_sink_unlocked_(BusinessType type, const file_event_handlers &event_handlers);
    BusinessType parse_business_type_(const details::log_msg &msg);

    filename_t base_dir_;
    std::size_t max_size_;
    std::size_t max_files_;
    bool use_msg_prefix_;
    file_event_handlers event_handlers_;

    std::unordered_map<BusinessType, filename_t, BusinessTypeHash> business_files_;
    std::unordered_map<BusinessType, std::shared_ptr<rotating_file_sink<Mutex>>, BusinessTypeHash> business_sinks_;
    std::function<BusinessType(const std::string&)> custom_parser_;
};

using business_rotating_sink_mt = business_rotating_sink<std::mutex>;
using business_rotating_sink_st = business_rotating_sink<details::null_mutex>;

}  // namespace sinks

//
// factory functions
//
template <typename Factory = spdlog::synchronous_factory>
std::shared_ptr<logger> business_rotating_logger_mt(const std::string &logger_name,
                                                     const filename_t &base_dir,
                                                     size_t max_file_size,
                                                     size_t max_files,
                                                     bool use_msg_prefix = true,
                                                     const file_event_handlers &event_handlers = {}) {
    return Factory::template create<sinks::business_rotating_sink_mt>(
        logger_name, base_dir, max_file_size, max_files, use_msg_prefix, event_handlers);
}

template <typename Factory = spdlog::synchronous_factory>
std::shared_ptr<logger> business_rotating_logger_st(const std::string &logger_name,
                                                     const filename_t &base_dir,
                                                     size_t max_file_size,
                                                     size_t max_files,
                                                     bool use_msg_prefix = true,
                                                     const file_event_handlers &event_handlers = {}) {
    return Factory::template create<sinks::business_rotating_sink_st>(
        logger_name, base_dir, max_file_size, max_files, use_msg_prefix, event_handlers);
}

}  // namespace spdlog

#ifdef SPDLOG_HEADER_ONLY
#include <spdlog/sinks/business_rotating_sink-inl.h>
#endif

// Copyright(c) 2015-present, Gabi Melman & spdlog contributors.
// Distributed under the MIT License (http://opensource.org/licenses/MIT)

#pragma once

#ifndef SPDLOG_HEADER_ONLY
#include <spdlog/sinks/business_rotating_sink.h>
#endif

#include <spdlog/common.h>
#include <spdlog/sinks/rotating_file_sink.h>

namespace spdlog {
namespace sinks {

template <typename Mutex>
SPDLOG_INLINE business_rotating_sink<Mutex>::business_rotating_sink(
    filename_t base_dir,
    std::size_t max_size,
    std::size_t max_files,
    bool use_msg_prefix,
    const file_event_handlers &event_handlers)
    : base_dir_(std::move(base_dir)),
      max_size_(max_size),
      max_files_(max_files),
      use_msg_prefix_(use_msg_prefix),
      event_handlers_(event_handlers) {
    init_business_paths_();
    init_sinks_(event_handlers);
}

template <typename Mutex>
SPDLOG_INLINE void business_rotating_sink<Mutex>::set_business_file_mapping(
    BusinessType type, const filename_t& filename) {
    std::lock_guard<Mutex> lock(base_sink<Mutex>::mutex_);
    business_files_[type] = filename;
    // Recreate sink with new filename
    auto it = business_sinks_.find(type);
    if (it != business_sinks_.end()) {
        business_sinks_.erase(it);
    }
    create_sink_unlocked_(type, event_handlers_);
}

template <typename Mutex>
SPDLOG_INLINE filename_t business_rotating_sink<Mutex>::get_current_filename(BusinessType type) {
    std::lock_guard<Mutex> lock(base_sink<Mutex>::mutex_);
    auto it = business_sinks_.find(type);
    if (it != business_sinks_.end()) {
        return it->second->filename();
    }
    return "";
}

template <typename Mutex>
SPDLOG_INLINE void business_rotating_sink<Mutex>::rotate_now(BusinessType type) {
    std::lock_guard<Mutex> lock(base_sink<Mutex>::mutex_);
    auto it = business_sinks_.find(type);
    if (it != business_sinks_.end()) {
        it->second->rotate_now();
    }
}

template <typename Mutex>
SPDLOG_INLINE void business_rotating_sink<Mutex>::set_business_parser(
    std::function<BusinessType(const std::string&)> parser) {
    std::lock_guard<Mutex> lock(base_sink<Mutex>::mutex_);
    custom_parser_ = parser;
}

template <typename Mutex>
SPDLOG_INLINE void business_rotating_sink<Mutex>::sink_it_(const details::log_msg &msg) {
    // Parse business type
    BusinessType business_type = parse_business_type_(msg);

    // Get sink for this business type
    // Note: base_sink::log() already holds the lock, so we don't need to acquire it again
    auto it = business_sinks_.find(business_type);
    if (it != business_sinks_.end()) {
        // Call log method - rotating_file_sink has its own mutex
        it->second->log(msg);
    }
}

template <typename Mutex>
SPDLOG_INLINE void business_rotating_sink<Mutex>::flush_() {
    for (auto& pair : business_sinks_) {
        pair.second->flush();
    }
}

template <typename Mutex>
SPDLOG_INLINE void business_rotating_sink<Mutex>::init_business_paths_() {
    business_files_[BusinessType::ScreenRecord]   = base_dir_ + "/screen_record.log";
    business_files_[BusinessType::DesktopOpen]    = base_dir_ + "/desktop_open.log";
    business_files_[BusinessType::KeyboardRecord] = base_dir_ + "/keyboard_record.log";
    business_files_[BusinessType::SoundRecord]    = base_dir_ + "/sound_record.log";
    business_files_[BusinessType::Unknown]        = base_dir_ + "/unknown.log";
}

template <typename Mutex>
SPDLOG_INLINE void business_rotating_sink<Mutex>::init_sinks_(const file_event_handlers &event_handlers) {
    create_sink_unlocked_(BusinessType::ScreenRecord, event_handlers);
    create_sink_unlocked_(BusinessType::DesktopOpen, event_handlers);
    create_sink_unlocked_(BusinessType::KeyboardRecord, event_handlers);
    create_sink_unlocked_(BusinessType::SoundRecord, event_handlers);
    create_sink_unlocked_(BusinessType::Unknown, event_handlers);
}

template <typename Mutex>
SPDLOG_INLINE void business_rotating_sink<Mutex>::create_sink_unlocked_(
    BusinessType type, const file_event_handlers &event_handlers) {
    auto file_it = business_files_.find(type);
    filename_t filename = (file_it != business_files_.end())
                          ? file_it->second
                          : base_dir_ + "/unknown.log";

    try {
        auto sink = std::make_shared<rotating_file_sink<Mutex>>(
            filename, max_size_, max_files_, false, event_handlers);
        business_sinks_[type] = sink;
    } catch (const spdlog_ex& ex) {
        // Ignore creation failure
    }
}

template <typename Mutex>
SPDLOG_INLINE BusinessType business_rotating_sink<Mutex>::parse_business_type_(const details::log_msg &msg) {
    // Priority 1: Custom parser
    if (custom_parser_) {
        std::string msg_str(msg.payload.data(), msg.payload.size());
        BusinessType type = custom_parser_(msg_str);
        if (type != BusinessType::Unknown) {
            return type;
        }
    }

    // Priority 2: Message prefix
    if (use_msg_prefix_) {
        std::string msg_str(msg.payload.data(), msg.payload.size());

        if (msg_str.find("[screen]") == 0 || msg_str.find("[SCREEN]") == 0) {
            return BusinessType::ScreenRecord;
        }
        if (msg_str.find("[desktop]") == 0 || msg_str.find("[DESKTOP]") == 0) {
            return BusinessType::DesktopOpen;
        }
        if (msg_str.find("[keyboard]") == 0 || msg_str.find("[KEYBOARD]") == 0) {
            return BusinessType::KeyboardRecord;
        }
        if (msg_str.find("[sound]") == 0 || msg_str.find("[SOUND]") == 0) {
            return BusinessType::SoundRecord;
        }
    }

    // Priority 3: Logger name
    std::string logger_name(msg.logger_name.data(), msg.logger_name.size());
    if (logger_name.find("screen") != std::string::npos) {
        return BusinessType::ScreenRecord;
    }
    if (logger_name.find("desktop") != std::string::npos) {
        return BusinessType::DesktopOpen;
    }
    if (logger_name.find("keyboard") != std::string::npos) {
        return BusinessType::KeyboardRecord;
    }
    if (logger_name.find("sound") != std::string::npos) {
        return BusinessType::SoundRecord;
    }

    return BusinessType::Unknown;
}

}  // namespace sinks
}  // namespace spdlog

#pragma once

#include <string>
#include <vector>
#include <ostream>
#include <iomanip>

struct Track {
    int id_ = 0;
    std::string title_;
    std::vector<std::string> singers_;
    int duration_ = 0;
    Track() = default;
    Track(int id, const std::string& title, const std::vector<std::string>& singers, int duration)
        : id_(id), title_(title), singers_(singers), duration_(duration) {
    }
    bool operator==(const Track& other) {
        return id_ == other.id_;
    }
};

inline std::ostream& operator<<(std::ostream& os, const Track& track) {
    int min = track.duration_ / 60;
    int sec = track.duration_ % 60;
    os << "[" << track.id_ << "] " << track.title_ << " ";
    for (size_t i = 0; i < track.singers_.size(); i++) {
        os << track.singers_[i];
        if (i + 1 < track.singers_.size()) {
            os << ", ";
        }
    }
    os << " " << std::setw(2) << std::setfill('0') << min << ":" << std::setw(2)
       << std::setfill('0') << sec;
    return os;
}
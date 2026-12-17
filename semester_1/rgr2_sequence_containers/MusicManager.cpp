#include "MusicManager.h"
#include <algorithm>
#include <fstream>

MusicManager::MusicManager(size_t max_history_size_M, size_t save_every_K)
    : curr_idx_(0), M(max_history_size_M), K(save_every_K), now_in_history(0) {
}

void MusicManager::AddToPlaylist(const Track& track) {
    for (const auto& exist_track : playlist_) {
        if (exist_track.id_ == track.id_) {
            throw "Track already in playlist";
        }
    }
    playlist_.push_back(track);
}

void MusicManager::PlayTrack(size_t idx) {
    if (playlist_.empty()) {
        throw "Playlist is empty";
    }
    if (idx >= playlist_.size()) {
        throw "Incorrect track number";
    }
    curr_idx_ = idx;
    AddToHistory(playlist_[curr_idx_]);
}

void MusicManager::SeekPlaylist(int offset) {
    if (playlist_.empty()) {
        throw "Playlist is empty";
    }
    long long new_idx = static_cast<long long>(curr_idx_) + offset;
    if (new_idx < 0) {
        new_idx = 0;
    } else if (new_idx >= static_cast<long long>(playlist_.size())) {
        new_idx = static_cast<long long>(playlist_.size()) - 1;
    }
    PlayTrack(new_idx);
}

void MusicManager::SwapTracks(size_t first_idx, size_t sec_idx) {
    if (first_idx >= playlist_.size() || sec_idx >= playlist_.size()) {
        throw "Incorrect index for swap";
    }
    if (first_idx == sec_idx) {
        return;
    }
    std::swap(playlist_[first_idx], playlist_[sec_idx]);
}

void MusicManager::AddFirstInQueue(const Track& track) {
    play_next_.push_front(track);
}

void MusicManager::AddLastInQueue(const Track& track) {
    play_next_.push_back(track);
}

void MusicManager::PopQueue() {
    if (play_next_.empty()) {
        throw "Queue is empty";
    }
    Track new_track = play_next_.front();
    play_next_.pop_front();
    AddToHistory(new_track);
}

void MusicManager::AddToHistory(const Track& track) {
    history_.push_front(track);
    if (history_.size() > M) {
        history_.pop_back();
    }
    now_in_history++;
    if (K > 0 && now_in_history % K == 0) {
        SaveHistoryToFile();
    }
}

void MusicManager::SaveHistoryToFile() const {
    std::ofstream out("history.txt");
    if (!out.is_open()) {
        throw "Couldn't open file history.txt";
    }
    for (const auto& track : history_) {
        out << track << "\n";
    }
}

void MusicManager::DeleteFromHistory(int id) {
    bool flag = false;
    for (auto it = history_.begin(); it != history_.end();) {
        if (it->id_ == id) {
            it = history_.erase(it);
            flag = true;
        } else {
            it++;
        }
    }
    if (!flag) {
        throw "No track in history with this id";
    } else {
        SaveHistoryToFile();
    }
}
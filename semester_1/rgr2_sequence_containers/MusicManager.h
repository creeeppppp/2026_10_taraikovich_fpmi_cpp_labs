#pragma once

#include "Track.h"
#include <vector>
#include <deque>
#include <list>

class MusicManager {
private:
    std::vector<Track> playlist_;
    size_t curr_idx_ = 0;

    std::deque<Track> play_next_;

    std::list<Track> history_;
    size_t M = 10;
    size_t K = 1;
    size_t now_in_history = 0;

    void SaveHistoryToFile() const;

public:
    void AddToPlaylist(const Track& track);
    void PlayTrack(size_t idx);
    void SeekPlaylist(int offset);
    void SwapTracks(size_t first_idx, size_t sec_idx);

    void AddFirstInQueue(const Track& track);
    void AddLastInQueue(const Track& track);
    void PopQueue();

    void AddToHistory(const Track& track);
    void DeleteFromHistory(int id);

    MusicManager(size_t max_history_size_M, size_t save_every_K);
};

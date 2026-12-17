#include "MusicManager.h"
#include "Track.h"

#include <vector>
#include <iostream>

int main() {
    MusicManager manager(5, 1);

    Track track1(1, "Marina Alexandrovna", {"Easy ui"}, 276);
    Track track2(2, "Marina Alexandrovna remix", {"Easy ui", "Kostya Ribalovsky"}, 1488);
    Track track3(3, "Marina Alexandrovna slow", {"Easy ui"}, 329);
    Track track4(4, "Marina Alexandrovna ultra slow", {"Easy ui"}, 401);
    Track track5(5, "Marina Alexandrovna phonk", {"Easy ui"}, 107);
    Track track6(6, "Marina Alexandrovna country", {"Easy ui", "Polina Susha"}, 301);

    std::cout << "Playlist\n";
    manager.AddToPlaylist(track1);
    manager.AddToPlaylist(track2);
    manager.AddToPlaylist(track6);

    manager.PlayTrack(0);

    manager.SeekPlaylist(2);
    manager.SeekPlaylist(-1);
    manager.SeekPlaylist(-50);

    manager.SwapTracks(0, 2);
    manager.PlayTrack(0);

    std::cout << "\n2.Queue\n";
    manager.AddLastInQueue(track4);
    manager.AddLastInQueue(track6);
    manager.AddLastInQueue(track3);

    manager.PopQueue();
    manager.PopQueue();

    std::cout << "\n3.History \n";
    manager.AddToHistory(track1);
    try {
        manager.DeleteFromHistory(1);
    } catch (const char* error) {
        std::cout << error;
    }
    try {
        manager.DeleteFromHistory(999);
    } catch (const char* error) {
        std::cout << error;
    }

    return 0;
}
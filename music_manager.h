#pragma once
#include <deque>
#include <list>
#include <string>
#include <vector>
struct Track {
    int id;
    std::string title;
    std::string singers;
    int duration;
};
class MusicManager {
public:
    MusicManager(int max_history, int save_step);
    void AddTrack(const Track& track);
    void PlayByIndex(int index);
    void Skip(int step);
    void SwapTracks(int idx1, int idx2);

    void PlayNext(const Track& track);
    void AddToQueue(const Track& track);
    void Play();

    void RemoveFromHistory(int id);
    void ShowHistory() const;
private:
    std::vector<Track> playlist_;
    std::deque<Track> queue_;
    std::list<Track> history_;
    int current_idx_ = -1;
    int max_history_;
    int save_step_;
    int counter_ = 0;

    void StartTrack(const Track& track);
    void AddToHistory(const Track& track);
    void SaveToFile() const;
};

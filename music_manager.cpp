#include "music_manager.h"
#include <fstream>
#include <iostream>
#include <utility>
MusicManager::MusicManager(int max_history, int save_step){
    max_history_ = max_history;
    save_step_ = save_step;
}
void MusicManager::AddTrack(const Track& track){
    playlist_.push_back(track);
    if(current_idx_ == -1){
        current_idx_ = 0;
    }
}
void MusicManager::PlayByIndex(int index){
    if(index < 0 || index >= (int)playlist_.size()){
        std::cout << "Incorrect number of track"<<std::endl;
        return;
    }
    current_idx_ = index;
    StartTrack(playlist_[current_idx_]);
}
void MusicManager::Skip(int step){
    if(playlist_.empty()){
        std::cout << "Playlist is empty"<<std::endl;
        return;
    }
    int next_idx = current_idx_+ step;
    if(next_idx < 0){
        next_idx = 0;
    }
    if(next_idx >= (int)playlist_.size()){
        next_idx = (int)playlist_.size()-1;
    }
    current_idx_ = next_idx;
    StartTrack(playlist_[current_idx_]);
}
void MusicManager::SwapTracks(int idx1, int idx2){
    if(idx1 < 0 || idx1 >= (int)playlist_.size() || idx2 < 0 || idx2 >= (int)playlist_.size()){
        std::cout << "Index error"<<std::endl;
        return;
    }
    std::swap(playlist_[idx1], playlist_[idx2]);
}
void MusicManager::PlayNext(const Track& track){
    queue_.push_front(track);
}
void MusicManager::AddToQueue(const Track& track){
    queue_.push_back(track);
}
void MusicManager::Play(){
    if(!queue_.empty()){
        Track t = queue_.front();
        queue_.pop_front();
        StartTrack(t);
        return;
    }
    if(!playlist_.empty()){
        current_idx_++;
        if(current_idx_ >= (int)playlist_.size()){
            current_idx_ = 0;
        }
        StartTrack(playlist_[current_idx_]);
    }
}
void MusicManager::RemoveFromHistory(int id){
    for(auto i = history_.begin(); i != history_.end();++i){
        if(i->id == id){
            history_.erase(i);
            SaveToFile();
            std::cout<< "Track "<<id<<" removed from history"<<std::endl;
            return;
        }
    }
    std::cout<<"Track is not founded"<<std::endl;
}
void MusicManager::ShowHistory() const {
    std::cout<<"History:"<<std::endl;
    for(const auto& t: history_){
        std::cout<<t.id<<". "<<t.singers<<" - "<<t.title<<" (" << t.duration << "s)"<<std::endl;
    }
}
void MusicManager::StartTrack(const Track& track){
    std::cout<<"Play: "<<track.singers<<" - "<<track.title<<std::endl;
    AddToHistory(track);
}
void MusicManager::AddToHistory(const Track& track){
    history_.push_front(track);
    if((int)history_.size()> max_history_){
        history_.pop_back();
    }
    counter_++;
    if(counter_ >=save_step_){
        SaveToFile();
        counter_ = 0;
    }
}
void MusicManager::SaveToFile() const {
    std::ofstream file("history.txt");
    if(!file.is_open()){
        return;
    }
    for (const auto& t : history_) {
        file<<t.id<<" | "<<t.title<<" | "<<t.singers<<" | "<< t.duration<<std::endl;
    }
}
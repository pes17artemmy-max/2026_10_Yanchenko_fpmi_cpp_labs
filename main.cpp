#include "music_manager.h"
int main() {
    MusicManager player(4, 2);
    player.AddTrack({ 1, "Song1", "Singer1", 185 });
    player.AddTrack({ 2, "Song2", "Singer2", 204 });
    player.AddTrack({ 3, "Song3", "Singer3", 216 });
    player.AddTrack({ 4, "Song4", "Singer4", 352 });
    player.PlayByIndex(0);
    player.Skip(2);
    player.SwapTracks(0, 2);
    player.AddToQueue({ 4, "Song1", "Singer1", 354 });
    player.PlayNext({ 5, "Song2", "Singer2", 250 });
    player.Play();
    player.Play();
    player.ShowHistory();
    player.RemoveFromHistory(3);
    player.ShowHistory();



    return 0;
}
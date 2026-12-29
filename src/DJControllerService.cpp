#include "DJControllerService.h"
#include "MP3Track.h"
#include "WAVTrack.h"
#include <iostream>
#include <memory>

DJControllerService::DJControllerService(size_t cache_size)
    : cache(cache_size) {}
/** Refresh a cached track or clone and insert it; return hit/miss/eviction status. */
int DJControllerService::loadTrackToCache(AudioTrack& track) {
    if(cache.contains(track.get_title())){
        cache.get(track.get_title());
        return 1;
    }
    AudioTrack* c_track = track.clone().release();
    if(!c_track){
        std::cout << "[DJControllerService] Error: Track cloning failed for " << track.get_title() << std::endl;
        return 0;
    }
    c_track->load();
    c_track->analyze_beatgrid();
    if(cache.put(PointerWrapper<AudioTrack>(c_track)))
        return -1;
    else
        return 0;
}

void DJControllerService::set_cache_size(size_t new_size) {
    cache.set_capacity(new_size);
}
void DJControllerService::displayCacheStatus() const {
    std::cout << "\n=== Cache Status ===\n";
    cache.displayStatus();
    std::cout << "====================\n";
}

/** Return the cached track and update its recency. */
AudioTrack* DJControllerService::getTrackFromCache(const std::string& track_title) {
    return cache.get(track_title);
}

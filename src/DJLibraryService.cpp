#include "DJLibraryService.h"
#include "SessionFileParser.h"
#include "MP3Track.h"
#include "WAVTrack.h"
#include <iostream>
#include <memory>
#include <filesystem>


DJLibraryService::DJLibraryService(const Playlist& playlist) 
    : playlist(playlist), library() {}
    
DJLibraryService::DJLibraryService(const DJLibraryService& other): playlist(other.playlist), library() {
    for(size_t i = 0; i < other.library.size(); i++)
        library.push_back(other.library[i]->clone().release());
}

DJLibraryService& DJLibraryService::operator=(const DJLibraryService& other){
    playlist = other.playlist;
    for(size_t i = 0; i < library.size(); i++)
        delete library[i];
    for(size_t i = 0; i < other.library.size(); i++)
        library.push_back(other.library[i]->clone().release());
    return *this;
}

DJLibraryService::~DJLibraryService(){
    for(size_t i = 0; i < library.size(); i++)
        delete library[i];
}

/**
 * @brief Load a playlist from track indices referencing the library
 * @param library_tracks Vector of track info from config
 */
void DJLibraryService::buildLibrary(const std::vector<SessionConfig::TrackInfo>& library_tracks) {
    for(size_t i = 0; i < library_tracks.size(); i++){
        AudioTrack* track = nullptr;
        std::string type = library_tracks[i].type;
        if(type == "MP3")
            track = new MP3Track(library_tracks[i].title, library_tracks[i].artists, 
            library_tracks[i].duration_seconds, library_tracks[i].bpm, library_tracks[i].extra_param1, library_tracks[i].extra_param2);
        else if(type == "WAV")
            track = new WAVTrack(library_tracks[i].title, library_tracks[i].artists, 
            library_tracks[i].duration_seconds, library_tracks[i].bpm, library_tracks[i].extra_param1, library_tracks[i].extra_param2); 
        if(track)
            library.push_back(track);
    }
    std::cout << "[INFO] Track library built: " << library_tracks.size() << " tracks loaded" << std::endl;
}

/**
 * @brief Display the current state of the DJ library playlist
 * 
 */
void DJLibraryService::displayLibrary() const {
    std::cout << "=== DJ Library Playlist: " 
              << playlist.get_name() << " ===" << std::endl;

    if (playlist.is_empty()) {
        std::cout << "[INFO] Playlist is empty.\n";
        return;
    }

    // Let Playlist handle printing all track info
    playlist.display();

    std::cout << "Total duration: " << playlist.get_total_duration() << " seconds" << std::endl;
}

/**
 * @brief Get a reference to the current playlist
 * 
 * @return Playlist& 
 */
Playlist& DJLibraryService::getPlaylist() {
    return playlist;
}

/** Find a track by its title in the current playlist. */
AudioTrack* DJLibraryService::findTrack(const std::string& track_title) {
    return playlist.find_track(track_title);
}

void DJLibraryService::loadPlaylistFromIndices(const std::string& playlist_name, 
                                               const std::vector<int>& track_indices) {
    std::cout << "[INFO] Loading playlist: " << playlist_name << std::endl;
    playlist = Playlist(playlist_name);
    for(size_t i = 0; i < track_indices.size(); i++){
        if(track_indices[i] - 1 < static_cast<int>(library.size()) && track_indices[i] - 1 >= 0){
            AudioTrack* track = library[track_indices[i] - 1]->clone().release();
            if(track){
                track->load();
                track->analyze_beatgrid();
                playlist.add_track(track);
            }
            else
                std::cout << "[DJLibraryService] Error: Track cloning failed for " << library[track_indices[i] - 1]->get_title() << std::endl;
        }
        else
            std::cout << "[WARNING] Invalid track index: " << track_indices[i] << std::endl;
    }
    std::cout << "[INFO] Playlist loaded: " << playlist_name << "(" << playlist.get_track_count() << " tracks)" << std::endl;
}
/** Return the titles in the current playlist. */
std::vector<std::string> DJLibraryService::getTrackTitles() const {
    std::vector<AudioTrack*> p = playlist.getTracks();
    std::vector<std::string> titles;
    for(size_t i = 0; i < p.size(); i++){
        titles.push_back(p[i]->get_title());
    }
    return titles;
}

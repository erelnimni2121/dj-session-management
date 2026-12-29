#include "MixingEngineService.h"
#include <iostream>
#include <memory>


/** Initialize empty decks and default mixing settings. */
MixingEngineService::MixingEngineService()
    : decks {nullptr, nullptr}, active_deck(0), auto_sync(false), bpm_tolerance (0) {
        std::cout << "[MixingEngineService] Initialized with 2 empty decks." << std::endl;
    }

/** Release tracks owned by both decks. */
MixingEngineService::~MixingEngineService() {
    std::cout << "[MixingEngineService] Cleaning up decks..." << std::endl;
    delete decks[0];
    delete decks[1];
    decks[0] = nullptr;
    decks[1] = nullptr;
}


/** Clone and load onto the target deck; return its index, or -1 on clone failure. */
int MixingEngineService::loadTrackToDeck(const AudioTrack& track) {
    bool switched = decks[0] || decks[1];
    std::cout << "\n=== Loading Track to Deck ===" << std::endl;
    PointerWrapper<AudioTrack> t = track.clone();
    if(!t){
        std::cout << "[ERROR] Track: " << track.get_title() << " failed to clone" << std::endl;
        return -1;
    }
    int target_deck = 0;
    if (switched){
        target_deck = 1 - active_deck;
    }
    std::cout << "[Deck Switch] Target deck: " << target_deck << std::endl;
    if(decks[target_deck]){
        delete decks[target_deck];
        decks[target_deck] = nullptr;
    }
    t->load();
    t->analyze_beatgrid();
    if(decks[active_deck] && auto_sync && !can_mix_tracks(t))
        sync_bpm(t);
    decks[target_deck] = t.release();
    std::cout << "[Load Complete] '" << decks[target_deck]->get_title() << "' is now loaded on deck " << target_deck << std::endl;
    /*
    if(switched){
        std::cout << "[Unload] Unloading previous deck " << active_deck << " " << decks[active_deck]->get_title() << std::endl;
        delete decks[active_deck];
        decks[active_deck] = nullptr;
    }
    */
    active_deck = target_deck;
    std::cout << "[Active Deck] Switched to deck " << target_deck << std::endl;
    return target_deck;
}

/**
 * @brief Display current deck status
 */
void MixingEngineService::displayDeckStatus() const {
    std::cout << "\n=== Deck Status ===\n";
    for (size_t i = 0; i < 2; ++i) {
        if (decks[i])
            std::cout << "Deck " << i << ": " << decks[i]->get_title() << std::endl;
        else
            std::cout << "Deck " << i << ": [EMPTY]" << std::endl;
    }
    std::cout << "Active Deck: " << active_deck << std::endl;
    std::cout << "===================\n";
}

/** Check whether the incoming BPM is within tolerance of the active deck. */
bool MixingEngineService::can_mix_tracks(const PointerWrapper<AudioTrack>& track) const {
    if(!decks[active_deck])
        return false;
    if(!track)
        return false;
    int a_bpm = decks[active_deck]->get_bpm();
    int n_bpm = track->get_bpm();
    return std::abs(a_bpm - n_bpm) <= bpm_tolerance;
}

/** Set incoming BPM to the integer average with the active deck BPM. */
void MixingEngineService::sync_bpm(const PointerWrapper<AudioTrack>& track) const {
    if(decks[active_deck] && track){
        int a_bpm = decks[active_deck]->get_bpm();
        int n_bpm = track->get_bpm();
        track->set_bpm((a_bpm + n_bpm)/2);
        std::cout << "[Sync BPM] Syncing BPM from " << n_bpm << " to " << track->get_bpm() << std::endl;
    }
}

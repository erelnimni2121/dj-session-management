#include "LRUCache.h"
#include <iostream>

LRUCache::LRUCache(size_t capacity)
    : slots(capacity), max_size(capacity), access_counter(0) {}

bool LRUCache::contains(const std::string& track_id) const {
    return findSlot(track_id) != max_size;
}

AudioTrack* LRUCache::get(const std::string& track_id) {
    size_t idx = findSlot(track_id);
    if (idx == max_size) return nullptr;
    return slots[idx].access(++access_counter);
}

/** Refresh matching entries; otherwise clone into an empty slot, evicting LRU if full. */
bool LRUCache::put(PointerWrapper<AudioTrack> track) {
    bool evicted = false;
    if(!track)
        return evicted;
    for (size_t i = 0; i < max_size; ++i) {
        if(slots[i].isOccupied() && track->get_title() == slots[i].getTrack()->get_title()){
            slots[i].access(++access_counter);
            return evicted;
        }
    }
    if(max_size == size()){
        evictLRU();
        evicted = true;
    }
    size_t index = findEmptySlot();
    slots[index].store(track.get()->clone(), ++access_counter);
    return evicted;
}

bool LRUCache::evictLRU() {
    size_t lru = findLRUSlot();
    if (lru == max_size || !slots[lru].isOccupied()) return false;
    slots[lru].clear();
    return true;
}

size_t LRUCache::size() const {
    size_t count = 0;
    for (const auto& slot : slots) if (slot.isOccupied()) ++count;
    return count;
}

void LRUCache::clear() {
    for (auto& slot : slots) {
        slot.clear();
    }
}

void LRUCache::displayStatus() const {
    std::cout << "[LRUCache] Status: " << size() << "/" << max_size << " slots used\n";
    for (size_t i = 0; i < max_size; ++i) {
        if(slots[i].isOccupied()){
            std::cout << "  Slot " << i << ": " << slots[i].getTrack()->get_title()
                      << " (last access: " << slots[i].getLastAccessTime() << ")\n";
        } else {
            std::cout << "  Slot " << i << ": [EMPTY]\n";
        }
    }
}

size_t LRUCache::findSlot(const std::string& track_id) const {
    for (size_t i = 0; i < max_size; ++i) {
        if (slots[i].isOccupied() && slots[i].getTrack()->get_title() == track_id) return i;
    }
    return max_size;

}

/** Find the occupied slot with the oldest access timestamp. */
size_t LRUCache::findLRUSlot() const {
    uint64_t min = UINT64_MAX;
    size_t index = max_size;
    for(size_t i=0; i<slots.size(); i++){
        if(slots[i].isOccupied() && slots[i].getLastAccessTime() < min){
            min = slots[i].getLastAccessTime();
            index = i;
        }
    }
    return index;
}

size_t LRUCache::findEmptySlot() const {
    for (size_t i = 0; i < max_size; ++i) {
        if (!slots[i].isOccupied()) return i;
    }
    return max_size;
}

void LRUCache::set_capacity(size_t capacity){
    if (max_size == capacity)
        return;
    //udpate max size
    max_size = capacity;
    //update the slots vector
    slots.resize(capacity);
}
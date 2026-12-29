#ifndef MP3TRACK_H
#define MP3TRACK_H

#include "AudioTrack.h"

/**
 * MP3Track - Represents an MP3 audio file with lossy compression
 * MP3 uses perceptual coding to reduce file size while maintaining acceptable quality
 * 
 * Track operation contracts:
 * - load(): simulate deck preparation (format-specific message); does not start playback.
 * - analyze_beatgrid(): run immediately after load() in the simulation for compatibility checks.
 * - get_quality_score(): derived from bitrate (e.g., normalized by 320kbps).
 * - clone(): return a deep polymorphic copy used by the mixer; source remains unchanged.
 */
class MP3Track : public AudioTrack {
private:
    int bitrate;        // Compression level: 128, 192, 320 kbps (higher = better quality)
    bool has_id3_tags;  // Whether file contains ID3 metadata (artist, album, etc.)

public:
    /**
     * Constructor for MP3Track
     */
    MP3Track(const std::string& title, const std::vector<std::string>& artists, 
             int duration, int bpm, int bitrate, bool has_tags = true);

    // ========== VIRTUAL FUNCTIONS ==========

    /** Simulate preparation of an MP3 track. */
    void load() override;

    /** Estimate beat count from duration and BPM. */
    void analyze_beatgrid() override;

    /** Calculate a bounded metadata-based quality score. */
    double get_quality_score() const override;

    /** Create an owning polymorphic copy of the track. */
    PointerWrapper<AudioTrack> clone() const override;

    // Getters
    int get_bitrate() const { return bitrate; }
    bool has_tags() const { return has_id3_tags; }
};

#endif // MP3TRACK_H
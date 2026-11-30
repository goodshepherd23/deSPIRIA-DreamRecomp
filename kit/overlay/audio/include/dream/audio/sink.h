// Audio output (WP2.5).
//
// The AICA produces one stereo sample per 44.1 kHz tick of the guest's virtual clock. The host's
// sound device consumes samples on its own real clock and never waits. Those two clocks are not the
// same clock, and everything awkward about audio output follows from that: run the guest faster
// than real time and samples pile up, slower and the device runs dry.
//
// The launcher paces the guest against the wall clock in windowed mode, so the two rates agree to
// within a fraction of a percent -- but not exactly: a sound card's clock drifts against the
// system's (and a 48 kHz device resamples). Measured on deSPIRIA, the guest ran about 0.25% ahead
// of the device, the queue sat at the high-water mark and the sink dropped a block every few
// seconds, which is a click each time. So the sink steers instead: after every block it nudges
// SDL's playback ratio, by at most half a percent, to hold the queue near half the high-water mark.
// Half a percent is far below what anyone hears as pitch. Dropping stays as the safeguard for a
// guest that sprints.
//
// Steering that gentle fills an empty queue slowly: half a percent of 44.1 kHz is about 220
// samples a second, so from empty it took some 19 seconds to reach the target. A device started
// on an empty queue therefore spent the game's first seconds -- when loading makes slow frames
// likeliest -- with almost no cushion, and every slow frame ran it dry: crackling at start. So the
// device stays paused until the queue reaches the target, and if it ever runs dry it pauses again
// until the queue is back at the target: one short gap instead of a run of crackles.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

struct SDL_AudioStream;

namespace dream::audio {

class Sink {
public:
    Sink() = default;
    ~Sink();
    Sink(const Sink&) = delete;
    Sink& operator=(const Sink&) = delete;

    // Opens the default playback device as 16-bit stereo at `rate`. False with error() set when
    // there is no device, which is an ordinary outcome on a build machine and not a failure worth
    // stopping a run for.
    bool open(unsigned rate = 44100);
    void close();
    bool is_open() const noexcept { return stream_ != nullptr; }

    // One stereo sample from the AICA. Buffered until a block is worth sending.
    void push(std::int16_t left, std::int16_t right);
    // Sends whatever is buffered, whether or not it fills a block. For the end of a run.
    void flush();

    // How many samples the device still has to play. The launcher uses it to tell "the guest is
    // ahead" from "the guest is behind" when it reports.
    unsigned queued_samples() const;

    // How full the queue is allowed to get before samples are dropped. Roughly a fifth of a second
    // at 44.1 kHz: enough to ride out a slow frame, short enough that sound stays in step with the
    // picture.
    unsigned high_water = 8192;

    // `underruns`: times the device ran dry while playing and was paused to refill.
    std::uint64_t pushed = 0, dropped = 0, blocks = 0, underruns = 0;
    const std::string& error() const noexcept { return error_; }

private:
    static constexpr std::size_t kBlockFrames = 512;  // stereo frames per send
    // Largest change to the playback rate the steering may make, either way.
    static constexpr float kMaxSteer = 0.005f;

    // Sets the playback ratio from how far the queue is from its target.
    void steer();
    // The queue level steering holds, and the level a paused device waits for.
    unsigned target() const noexcept { return high_water / 2; }

    SDL_AudioStream* stream_ = nullptr;
    // False while the device is paused waiting for the queue to fill (at open, and after it runs dry).
    bool playing_ = false;
    std::vector<std::int16_t> block_;
    unsigned rate_ = 44100;
    std::string error_;
};

}  // namespace dream::audio

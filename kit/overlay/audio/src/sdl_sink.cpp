// See sink.h.
#include "dream/audio/sink.h"

#include <SDL3/SDL.h>

#include <algorithm>

namespace dream::audio {

Sink::~Sink() {
    close();
}

bool Sink::open(unsigned rate) {
    close();
    rate_ = rate;
    // SDL_Init is safe to call again when the window has already initialised the video subsystem;
    // each subsystem is counted separately.
    if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) {
        error_ = std::string("SDL_InitSubSystem(audio): ") + SDL_GetError();
        return false;
    }
    SDL_AudioSpec spec{};
    spec.format = SDL_AUDIO_S16;
    spec.channels = 2;
    spec.freq = static_cast<int>(rate);
    stream_ = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, nullptr, nullptr);
    if (!stream_) {
        error_ = std::string("SDL_OpenAudioDeviceStream: ") + SDL_GetError();
        return false;
    }
    // A device opened this way starts paused, so that an application can queue something before
    // the first sample is due. It stays paused until flush() has queued the target (see sink.h).
    playing_ = false;
    block_.reserve(kBlockFrames * 2);
    return true;
}

void Sink::close() {
    if (stream_) {
        SDL_DestroyAudioStream(stream_);
        stream_ = nullptr;
    }
    playing_ = false;
    block_.clear();
}

unsigned Sink::queued_samples() const {
    if (!stream_)
        return 0;
    const int bytes = SDL_GetAudioStreamQueued(stream_);
    if (bytes <= 0)
        return 0;
    return static_cast<unsigned>(bytes) / 4u;  // 16-bit stereo
}

void Sink::push(std::int16_t left, std::int16_t right) {
    if (!stream_)
        return;
    block_.push_back(left);
    block_.push_back(right);
    ++pushed;
    if (block_.size() < kBlockFrames * 2)
        return;
    // The guest is ahead of the device: throw this block away rather than let the delay between
    // what is on screen and what is heard grow without limit. Dropping is audible once, whereas a
    // queue that only grows is audible for the rest of the run.
    if (queued_samples() > high_water) {
        dropped += kBlockFrames;
        block_.clear();
        return;
    }
    flush();
}

void Sink::flush() {
    if (!stream_ || block_.empty())
        return;
    // Ran dry while playing: pause, so the queue refills to the target before sound resumes.
    if (playing_ && queued_samples() == 0) {
        SDL_PauseAudioStreamDevice(stream_);
        playing_ = false;
        ++underruns;
    }
    SDL_PutAudioStreamData(stream_, block_.data(),
                           static_cast<int>(block_.size() * sizeof(std::int16_t)));
    ++blocks;
    block_.clear();
    if (!playing_) {
        // Nothing plays while paused, so there is nothing to steer: wait for the cushion.
        if (queued_samples() < target())
            return;
        SDL_SetAudioStreamFrequencyRatio(stream_, 1.0f);
        if (!SDL_ResumeAudioStreamDevice(stream_))
            return;  // tried again on the next block
        playing_ = true;
    }
    steer();
}

void Sink::steer() {
    if (!stream_)
        return;
    // Proportional: a queue at the target plays at exactly 1.0, a full or empty one at the limit.
    // A steady drift settles where the error it leaves is just enough to cancel it, well inside
    // the high-water mark for any drift under the limit.
    const float target = static_cast<float>(this->target());
    const float error = (static_cast<float>(queued_samples()) - target) / target;
    const float ratio = 1.0f + std::clamp(error * kMaxSteer, -kMaxSteer, kMaxSteer);
    SDL_SetAudioStreamFrequencyRatio(stream_, ratio);
}

}  // namespace dream::audio

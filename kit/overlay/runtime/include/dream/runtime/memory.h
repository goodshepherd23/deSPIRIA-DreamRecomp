// Guest memory interface used by emitted code (docs/emitter-design.md).
//
// Emitted functions receive a Memory& and call these accessors with guest virtual addresses.
// The full Dreamcast map (RAM mirrors, VRAM views, MMIO dispatch, store queues) is WP2.1; the
// BareMemory implementation below is the harness's RAM-only substitute and traps on anything else.
#pragma once

#include <cstdint>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <string>

namespace dream {

class Memory {
public:
    virtual ~Memory() = default;

    // Guest accesses. Main RAM (area 3 and its mirrors, outside P4) is by far the most common
    // target, so when a fast RAM pointer has been enabled the access is a masked memcpy here, inline
    // in the caller, instead of a virtual call through the address decoder. Everything else, and
    // every store while something has to observe stores (write hash, write watch, replay
    // journal), goes to the *_slow virtuals, which are the full decoder.
    std::uint8_t read8(std::uint32_t a) {
        if (std::uint8_t* p = fast_read(a))
            return *p;
        return read8_slow(a);
    }
    std::uint16_t read16(std::uint32_t a) {
        if (std::uint8_t* p = fast_read(a))
            return load_as<std::uint16_t>(p);
        return read16_slow(a);
    }
    std::uint32_t read32(std::uint32_t a) {
        if (std::uint8_t* p = fast_read(a))
            return load_as<std::uint32_t>(p);
        return read32_slow(a);
    }
    std::uint64_t read64(std::uint32_t a) {
        if (std::uint8_t* p = fast_read(a))
            return load_as<std::uint64_t>(p);
        return read64_slow(a);
    }
    void write8(std::uint32_t a, std::uint8_t v) {
        if (std::uint8_t* p = fast_write(a))
            *p = v;
        else
            write8_slow(a, v);
    }
    void write16(std::uint32_t a, std::uint16_t v) {
        if (std::uint8_t* p = fast_write(a))
            std::memcpy(p, &v, 2);
        else
            write16_slow(a, v);
    }
    void write32(std::uint32_t a, std::uint32_t v) {
        if (std::uint8_t* p = fast_write(a))
            std::memcpy(p, &v, 4);
        else
            write32_slow(a, v);
    }
    void write64(std::uint32_t a, std::uint64_t v) {
        if (std::uint8_t* p = fast_write(a))
            std::memcpy(p, &v, 8);
        else
            write64_slow(a, v);
    }
    virtual void sq_write32(std::uint32_t addr, std::uint32_t v) = 0;
    virtual void sq_flush(std::uint32_t addr) = 0;

    // Turns the inline RAM path on (ram: 16 MB, the same bytes the decoder maps for area 3) or
    // off (nullptr). Stores take it only while `stores_fast` is true: leave it false whenever
    // stores must be seen one by one.
    void set_fast_ram(std::uint8_t* ram, bool stores_fast) noexcept {
        fast_ram_ = ram;
        fast_stores_ = ram && stores_fast;
    }

protected:
    virtual std::uint8_t read8_slow(std::uint32_t addr) = 0;
    virtual std::uint16_t read16_slow(std::uint32_t addr) = 0;
    virtual std::uint32_t read32_slow(std::uint32_t addr) = 0;
    virtual std::uint64_t read64_slow(std::uint32_t addr) = 0;
    virtual void write8_slow(std::uint32_t addr, std::uint8_t v) = 0;
    virtual void write16_slow(std::uint32_t addr, std::uint16_t v) = 0;
    virtual void write32_slow(std::uint32_t addr, std::uint32_t v) = 0;
    virtual void write64_slow(std::uint32_t addr, std::uint64_t v) = 0;

private:
    static constexpr std::uint32_t kFastRamMask = 16u * 1024 * 1024 - 1;
    // Area 3 (physical 0x0C000000-0x0FFFFFFF) through U0/P0, P1, P2 and P3. P4 (0xE0000000 and up)
    // shares those low bits but is the store queues and on-chip registers.
    static bool is_ram(std::uint32_t a) noexcept {
        return (a & 0x1C000000u) == 0x0C000000u && a < 0xE0000000u;
    }
    std::uint8_t* fast_read(std::uint32_t a) const noexcept {
        return fast_ram_ && is_ram(a) ? fast_ram_ + (a & kFastRamMask) : nullptr;
    }
    std::uint8_t* fast_write(std::uint32_t a) const noexcept {
        return fast_stores_ && is_ram(a) ? fast_ram_ + (a & kFastRamMask) : nullptr;
    }
    template <typename T>
    static T load_as(const std::uint8_t* p) noexcept {
        T v;
        std::memcpy(&v, p, sizeof(T));
        return v;
    }
    std::uint8_t* fast_ram_ = nullptr;
    bool fast_stores_ = false;
};

class BareMemory final : public Memory {
public:
    static constexpr std::uint32_t kRamSize = 16u * 1024 * 1024;

    BareMemory() : ram_(new std::uint8_t[kRamSize]()) {}

    std::uint8_t* ram() noexcept { return ram_.get(); }

    std::uint8_t read8_slow(std::uint32_t a) override { return ram_[idx(a)]; }
    std::uint16_t read16_slow(std::uint32_t a) override {
        std::uint16_t v;
        std::memcpy(&v, ram_.get() + idx(a), 2);
        return v;
    }
    std::uint32_t read32_slow(std::uint32_t a) override {
        std::uint32_t v;
        std::memcpy(&v, ram_.get() + idx(a), 4);
        return v;
    }
    std::uint64_t read64_slow(std::uint32_t a) override {
        std::uint64_t v;
        std::memcpy(&v, ram_.get() + idx(a), 8);
        return v;
    }
    void write8_slow(std::uint32_t a, std::uint8_t v) override { ram_[idx(a)] = v; }
    void write16_slow(std::uint32_t a, std::uint16_t v) override {
        std::memcpy(ram_.get() + idx(a), &v, 2);
    }
    void write32_slow(std::uint32_t a, std::uint32_t v) override {
        std::memcpy(ram_.get() + idx(a), &v, 4);
    }
    void write64_slow(std::uint32_t a, std::uint64_t v) override {
        std::memcpy(ram_.get() + idx(a), &v, 8);
    }
    void sq_write32(std::uint32_t a, std::uint32_t v) override { sq_[(a >> 2) & 15] = v; }
    void sq_flush(std::uint32_t) override {}  // no QACR mapping in the bare harness

private:
    std::uint32_t idx(std::uint32_t a) const {
        // Any P0/P1/P2/P3 alias of area 3 lands in RAM; RAM itself is mirrored across the 64 MB
        // area.
        if (((a & 0x1C000000u) != 0x0C000000u)) {
            char buf[64];
            std::snprintf(buf, sizeof buf, "BareMemory: access outside RAM at 0x%08x", a);
            throw std::out_of_range(buf);
        }
        return a & (kRamSize - 1);
    }

    std::unique_ptr<std::uint8_t[]> ram_;
    std::uint32_t sq_[16]{};
};

}  // namespace dream

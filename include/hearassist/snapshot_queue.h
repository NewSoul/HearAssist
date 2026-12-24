#pragma once

#include "hearassist/stereo_multiband_processor.h"

#include <array>
#include <atomic>
#include <cstddef>
#include <type_traits>

namespace hearassist {

// Bounded single-producer/single-consumer mailbox for immutable processing
// snapshots. The control thread is the sole producer; the audio thread is the
// sole consumer. No mutexes, waits, allocations, or syscalls are used.
class ProcessingSnapshotQueue final {
public:
    static constexpr std::size_t kStorageSlots = 4;
    static constexpr std::size_t kUsableCapacity = kStorageSlots - 1;

    ProcessingSnapshotQueue() = default;
    ProcessingSnapshotQueue(const ProcessingSnapshotQueue&) = delete;
    ProcessingSnapshotQueue& operator=(const ProcessingSnapshotQueue&) = delete;

    // Control thread only. Returns false when full; caller may retry later.
    [[nodiscard]] bool try_publish(const ProcessingSnapshot& snapshot) noexcept {
        if (!StereoMultibandProcessor::validate_snapshot(snapshot))
            return false;

        const std::size_t head = head_.load(std::memory_order_relaxed);
        const std::size_t next = increment(head);
        if (next == tail_.load(std::memory_order_acquire))
            return false;

        slots_[head] = snapshot;
        head_.store(next, std::memory_order_release);
        return true;
    }

    // Audio thread only. Copies the newest currently queued snapshot and drops
    // older queued updates. Returns false if no update is available.
    [[nodiscard]] bool try_consume_latest(ProcessingSnapshot& snapshot) noexcept {
        std::size_t tail = tail_.load(std::memory_order_relaxed);
        const std::size_t published_head = head_.load(std::memory_order_acquire);
        if (tail == published_head)
            return false;

        do {
            snapshot = slots_[tail];
            tail = increment(tail);
        } while (tail != published_head);

        tail_.store(tail, std::memory_order_release);
        return true;
    }

    [[nodiscard]] bool empty() const noexcept {
        return head_.load(std::memory_order_acquire) ==
               tail_.load(std::memory_order_acquire);
    }

private:
    [[nodiscard]] static constexpr std::size_t increment(std::size_t index) noexcept {
        return (index + 1u) % kStorageSlots;
    }

    std::array<ProcessingSnapshot, kStorageSlots> slots_{};
    alignas(64) std::atomic<std::size_t> head_{0};
    alignas(64) std::atomic<std::size_t> tail_{0};
};

static_assert(std::atomic<std::size_t>::is_always_lock_free,
              "SPSC queue requires lock-free size_t atomics on the target platform");
static_assert(std::is_trivially_copyable<ProcessingSnapshot>::value,
              "ProcessingSnapshot must remain trivially copyable for lock-free handoff");

} // namespace hearassist

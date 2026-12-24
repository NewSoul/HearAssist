#include "hearassist/snapshot_queue.h"

#include <atomic>
#include <cassert>
#include <thread>

using namespace hearassist;

int main() {
    ProcessingSnapshotQueue queue;
    ProcessingSnapshot snapshot;

    // Empty queue.
    assert(queue.empty());
    assert(!queue.try_consume_latest(snapshot));

    // Capacity is three entries; full queue rejects publication without blocking.
    for (int i = 1; i <= 3; ++i) {
        ProcessingSnapshot next;
        next.output_gain = GainDb{static_cast<float>(i)};
        assert(queue.try_publish(next));
    }
    ProcessingSnapshot overflow;
    overflow.output_gain = GainDb{4.0f};
    assert(!queue.try_publish(overflow));
    ProcessingSnapshot invalid;
    invalid.left.bands[0].ratio = 0.5f;
    assert(!queue.try_publish(invalid));

    // Consumer gets the newest queued value and discards stale intermediate updates.
    assert(queue.try_consume_latest(snapshot));
    assert(snapshot.output_gain.value() == 3.0f);
    assert(queue.empty());

    // Ring indices wrap correctly.
    for (int i = 10; i < 13; ++i) {
        ProcessingSnapshot next;
        next.output_gain = GainDb{static_cast<float>(i)};
        assert(queue.try_publish(next));
    }
    assert(queue.try_consume_latest(snapshot));
    assert(snapshot.output_gain.value() == 12.0f);
    assert(queue.empty());

    // Concurrent SPSC stress: monotonic snapshots must never tear or reorder.
    ProcessingSnapshotQueue concurrent_queue;
    std::atomic<bool> producer_done{false};
    std::atomic<int> ordering_errors{0};
    constexpr int update_count = 50000;
    float last_seen = 0.0f;

    std::thread producer([&] {
        for (int i = 1; i <= update_count; ++i) {
            ProcessingSnapshot next;
            next.output_gain = GainDb{static_cast<float>(i)};
            while (!concurrent_queue.try_publish(next))
                std::this_thread::yield();
        }
        producer_done.store(true, std::memory_order_release);
    });

    std::thread consumer([&] {
        ProcessingSnapshot latest;
        while (!producer_done.load(std::memory_order_acquire) ||
               !concurrent_queue.empty()) {
            if (concurrent_queue.try_consume_latest(latest)) {
                const float value = latest.output_gain.value();
                if (value <= last_seen)
                    ordering_errors.fetch_add(1, std::memory_order_relaxed);
                last_seen = value;
            } else {
                std::this_thread::yield();
            }
        }
    });

    producer.join();
    consumer.join();

    assert(ordering_errors.load(std::memory_order_relaxed) == 0);
    assert(last_seen == static_cast<float>(update_count));
    assert(concurrent_queue.empty());

    return 0;
}

#pragma once

namespace hearassist {

// Strongly typed quantities. These wrappers intentionally do not define
// implicit conversions between different decibel reference domains.
template <typename Tag>
class DecibelQuantity final {
public:
    constexpr DecibelQuantity() noexcept : value_(0.0f) {}
    explicit constexpr DecibelQuantity(float value) noexcept : value_(value) {}

    [[nodiscard]] constexpr float value() const noexcept {
        return value_;
    }

private:
    float value_;
};

struct DbHLTag;
struct DbSPLTag;
struct DbFSTag;
struct GainDbTag;

using DbHL = DecibelQuantity<DbHLTag>;
using DbSPL = DecibelQuantity<DbSPLTag>;
using DbFS = DecibelQuantity<DbFSTag>;
using GainDb = DecibelQuantity<GainDbTag>;

} // namespace hearassist

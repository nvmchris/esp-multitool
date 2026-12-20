#pragma once
#include <cstdint>
#include <deque>

// Tracks transmit time against an allowed share (in percent) of a rolling window.
// Time is passed in by the caller (ms, monotonic) so the class is host-testable.
class DutyCycle {
   public:
    // percent in [0,100]; windowMs defaults to one hour.
    explicit DutyCycle(uint32_t percent, uint32_t windowMs = 3600000UL);

    // Total allowed on-air time per window, in ms.
    uint32_t budgetMs() const { return budgetMs_; }
    // On-air time used within the window ending at nowMs.
    uint32_t usedMs(uint32_t nowMs);
    // Remaining on-air time at nowMs.
    uint32_t remainingMs(uint32_t nowMs);
    // True if a transmission of durationMs starting at nowMs fits the budget.
    bool canTransmit(uint32_t nowMs, uint32_t durationMs);
    // Records a transmission if it fits; returns false (and records nothing) otherwise.
    bool record(uint32_t nowMs, uint32_t durationMs);

   private:
    struct Tx {
        uint32_t start;
        uint32_t duration;
    };
    void prune(uint32_t nowMs);

    uint32_t budgetMs_;
    uint32_t windowMs_;
    std::deque<Tx> log_;
};

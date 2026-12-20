#include "duty_cycle.h"

DutyCycle::DutyCycle(uint32_t percent, uint32_t windowMs) : windowMs_(windowMs) {
    if (percent > 100) percent = 100;
    budgetMs_ = static_cast<uint32_t>(static_cast<uint64_t>(windowMs) * percent / 100);
}

// Drops transmissions that ended before the window start.
// Unsigned subtraction keeps this correct across uint32 millisecond rollover.
void DutyCycle::prune(uint32_t nowMs) {
    while (!log_.empty() && nowMs - log_.front().start >= windowMs_ + log_.front().duration) {
        log_.pop_front();
    }
}

uint32_t DutyCycle::usedMs(uint32_t nowMs) {
    uint64_t used = 0;
    for (const Tx& tx : log_) {
        uint32_t age = nowMs - tx.start;               // time since tx began
        if (age >= windowMs_ + tx.duration) continue;  // fully outside window
        if (age > windowMs_) {
            used += tx.duration - (age - windowMs_);  // partly outside: count the part inside
        } else {
            used += tx.duration;
        }
    }
    prune(nowMs);
    return static_cast<uint32_t>(used);
}

uint32_t DutyCycle::remainingMs(uint32_t nowMs) {
    uint32_t used = usedMs(nowMs);
    return used >= budgetMs_ ? 0 : budgetMs_ - used;
}

bool DutyCycle::canTransmit(uint32_t nowMs, uint32_t durationMs) {
    return durationMs <= remainingMs(nowMs);
}

bool DutyCycle::record(uint32_t nowMs, uint32_t durationMs) {
    if (!canTransmit(nowMs, durationMs)) return false;
    log_.push_back({nowMs, durationMs});
    return true;
}

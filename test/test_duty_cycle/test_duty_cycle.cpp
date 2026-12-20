#include <unity.h>

#include "duty_cycle.h"

void setUp() {}
void tearDown() {}

// 1% of 1 h = 36000 ms
void test_budget_is_percent_of_window() {
    DutyCycle dc(1);
    TEST_ASSERT_EQUAL_UINT32(36000, dc.budgetMs());
}

void test_exactly_at_budget_allowed_then_blocked() {
    DutyCycle dc(1);
    TEST_ASSERT_TRUE(dc.record(0, 36000));
    TEST_ASSERT_EQUAL_UINT32(0, dc.remainingMs(36000));
    TEST_ASSERT_FALSE(dc.canTransmit(36000, 1));
    TEST_ASSERT_FALSE(dc.record(36000, 1));
}

void test_over_budget_rejected_and_not_recorded() {
    DutyCycle dc(1);
    TEST_ASSERT_FALSE(dc.record(0, 36001));
    TEST_ASSERT_EQUAL_UINT32(0, dc.usedMs(0));
}

void test_window_rollover_frees_budget() {
    DutyCycle dc(1);
    TEST_ASSERT_TRUE(dc.record(0, 36000));
    // Still inside the window just before it fully passes the tx end.
    TEST_ASSERT_FALSE(dc.canTransmit(3599999, 1));
    // Once the whole tx has left the window the budget is back.
    TEST_ASSERT_EQUAL_UINT32(0, dc.usedMs(3600000 + 36000));
    TEST_ASSERT_TRUE(dc.canTransmit(3600000 + 36000, 36000));
}

void test_partial_tx_counts_only_part_inside_window() {
    DutyCycle dc(1);
    TEST_ASSERT_TRUE(dc.record(0, 36000));
    // 1000 ms past window length: first 1000 ms of the tx are outside.
    TEST_ASSERT_EQUAL_UINT32(35000, dc.usedMs(3601000));
    TEST_ASSERT_EQUAL_UINT32(1000, dc.remainingMs(3601000));
}

void test_millis_rollover() {
    DutyCycle dc(1);
    uint32_t start = 0xFFFFFFFFu - 100;
    TEST_ASSERT_TRUE(dc.record(start, 36000));
    TEST_ASSERT_EQUAL_UINT32(36000, dc.usedMs(start + 5000));  // wraps past 0
    TEST_ASSERT_FALSE(dc.canTransmit(start + 5000, 1));
}

void test_zero_and_full_percent() {
    DutyCycle none(0);
    TEST_ASSERT_FALSE(none.canTransmit(0, 1));
    DutyCycle all(150);  // clamped to 100
    TEST_ASSERT_EQUAL_UINT32(3600000, all.budgetMs());
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_budget_is_percent_of_window);
    RUN_TEST(test_exactly_at_budget_allowed_then_blocked);
    RUN_TEST(test_over_budget_rejected_and_not_recorded);
    RUN_TEST(test_window_rollover_frees_budget);
    RUN_TEST(test_partial_tx_counts_only_part_inside_window);
    RUN_TEST(test_millis_rollover);
    RUN_TEST(test_zero_and_full_percent);
    return UNITY_END();
}

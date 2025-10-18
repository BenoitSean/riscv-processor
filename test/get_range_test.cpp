#include "../src/helper.hpp"
#include "../src/logging.hpp"
#include <fmt/core.h>
#include <fmt/format.h> // For fmt::format

int main() {
    // Test case 1: Normal range
    uint32_t data1 = 0b11110000111100001111000011110000;
    uint32_t result1 = get_range(data1, 4, 11);
    ASSERT(result1 == 0b1111, fmt::format("Test case 1 failed, got {:b}", result1));
    // Test case 2: Single bit range
    uint32_t data2 = 0b10101010;
    uint32_t result2 = get_range(data2, 3, 3);
    ASSERT(result2 == 0b1, fmt::format("Test case 2 failed, got {:b}", result2));
    // Test case 3: Full range
    uint32_t data3 = 0xFFFFFFFF;
    uint32_t result3 = get_range(data3, 0, 31);
    ASSERT(result3 == 0xFFFFFFFF, fmt::format("Test case 3 failed, got {:b}", result3));
    // Test case 4: Edge case - start_pos == end_pos
    uint32_t data4 = 0b00000001;
    uint32_t result4 = get_range(data4, 0, 0);
    ASSERT(result4 == 0b1, fmt::format("Test case 4 failed, got {:b}", result4));
    // Test case 5: Invalid range - start_pos > end_pos
    try {
        get_range(0b10101010, 5, 3);
        exit(1); // Should not reach here
    } catch (...) {
        // Expected to catch an exception
        ASSERT(true, "Test case 5 failed - exception thrown");
    }
}
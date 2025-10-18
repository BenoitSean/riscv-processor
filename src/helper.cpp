#include "helper.hpp"
#include "logging.hpp"

uint32_t get_range(uint32_t data, uint8_t start_pos, uint8_t end_pos){
    ASSERT(start_pos < 32, "Invalid start pos");
    ASSERT(end_pos < 32, "Invalid end pos");
    ASSERT(end_pos >= start_pos, "End pos must be greater than start pos");

    uint64_t mask = (1ull << (end_pos - start_pos + 1)) - 1;
    return (data >> start_pos) & mask;
}
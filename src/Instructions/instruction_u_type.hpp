#include "instruction.hpp"

class Instruction_U_Type : public Instruction {
    protected:
        uint8_t rd;
        uint32_t immediate;
    public:
        void decode(uint32_t raw_instruction);
        bool rd_valid() override { return true; }
        bool immediate_valid() override { return true; }
        uint8_t get_rd() override { return rd; }
        uint32_t get_immediate() override { return immediate; }
};
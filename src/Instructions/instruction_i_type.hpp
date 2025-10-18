#include "instruction.hpp"

class Instruction_I_Type : public Instruction {
    protected:
        uint8_t rd;
        uint8_t funct3;
        uint8_t rs1;
        uint32_t immediate;
    public:
        void decode(uint32_t raw_instruction);
        bool rd_valid() override { return true; }
        bool rs1_valid() override { return true; }
        bool immediate_valid() override { return true; }
        bool funct3_valid() override { return true; }
        uint8_t get_rd() override { return rd; }
        uint8_t get_rs1() override { return rs1; }
        uint32_t get_immediate() override { return immediate; }
        uint8_t get_funct3() override { return funct3; }
};
#include "instruction.hpp"

class Instruction_B_Type : public Instruction {
    protected:
        uint8_t funct3;
        uint8_t rs1;
        uint8_t rs2;
        uint32_t immediate;
    public:
        void decode(uint32_t raw_instruction);
        bool rs1_valid() override { return true; }
        bool rs2_valid() override { return true; }
        bool immediate_valid() override { return true; }
        bool funct3_valid() override { return true; }
        uint8_t get_rs1() override { return rs1; }
        uint8_t get_rs2() override { return rs2; }
        uint32_t get_immediate() override { return immediate; }
        uint8_t get_funct3() override { return funct3; }
        void execute() override;

};
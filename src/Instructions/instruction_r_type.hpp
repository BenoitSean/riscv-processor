#include <cstdint>
#include "instruction.hpp"
#include "helper.hpp"
#include "defines.hpp"

class Instruction_R_Type : public Instruction {
    protected:
        uint8_t rd;
        uint8_t funct3;
        uint8_t rs1;
        uint8_t rs2;
        uint8_t funct7;
         
    public:
        void decode(uint32_t raw_instruction);
        bool rd_valid() override { return true; } 
        bool rs1_valid() override { return true; }
        bool rs2_valid() override { return true; }
        bool funct3_valid() override { return true; }
        bool funct7_valid() override { return true; }
        uint8_t get_rd() override { return rd; }
        uint8_t get_rs1() override { return rs1; }
        uint8_t get_rs2() override { return rs2; }
        uint8_t get_funct3() override { return funct3; }
        uint8_t get_funct7() override { return funct7; }
        void execute() override;

};


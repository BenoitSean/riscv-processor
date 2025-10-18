#include "instruction_b_type.hpp"
#include "helper.hpp"
#include "defines.hpp"

void Instruction_B_Type::decode(uint32_t raw_instruction){
    opcode = get_range(raw_instruction, OPCODE_START, OPCODE_END);
    funct3 = get_range(raw_instruction, FUNCT3_START, FUNCT3_END);
    rs1 = get_range(raw_instruction, RS1_START, RS1_END);
    rs2 = get_range(raw_instruction, RS2_START, RS2_END);
    immediate = (get_range(raw_instruction, IMM_B_START_1, IMM_B_END_1) << 1) | (get_range(raw_instruction, IMM_B_START_2, IMM_B_END_2) << 5) | (get_range(raw_instruction, IMM_B_BIT_11, IMM_B_BIT_11) << 11) | (get_range(raw_instruction, IMM_B_BIT_12, IMM_B_BIT_12) << 12);
    encoding_type = B_TYPE;
    encoding = raw_instruction;
}
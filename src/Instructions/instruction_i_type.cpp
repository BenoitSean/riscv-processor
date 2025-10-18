#include "instruction_i_type.hpp"
#include "helper.hpp"
#include "defines.hpp"

void Instruction_I_Type::decode(uint32_t raw_instruction){
    opcode = get_range(raw_instruction, OPCODE_START, OPCODE_END); 
    rd = get_range(raw_instruction, RD_START, RD_END);
    funct3 = get_range(raw_instruction, FUNCT3_START, FUNCT3_END);
    rs1 = get_range(raw_instruction, RS1_START, RS1_END);
    immediate = get_range(raw_instruction, IMM_I_START, IMM_I_END);
    encoding_type = I_TYPE;
    encoding = raw_instruction;
}
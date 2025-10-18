#include "instruction_s_type.hpp"
#include "helper.hpp"
#include "defines.hpp"

void Instruction_S_Type::decode(uint32_t raw_instruction){
    opcode = get_range(raw_instruction, OPCODE_START, OPCODE_END);
    funct3 = get_range(raw_instruction, FUNCT3_START, FUNCT3_END);
    rs1 = get_range(raw_instruction, RS1_START, RS1_END);
    rs2 = get_range(raw_instruction, RS2_START, RS2_END);
    immediate = (get_range(raw_instruction, IMM_S_START_1, IMM_S_END_1)) | (get_range(raw_instruction, IMM_S_START_2, IMM_S_END_2) << 5);
    encoding_type = S_TYPE;
    encoding = raw_instruction;
}
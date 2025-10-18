#include "instruction_j_type.hpp"
#include "helper.hpp"
#include "defines.hpp"

void Instruction_J_Type::decode(uint32_t raw_instruction){
    opcode = get_range(raw_instruction, OPCODE_START, OPCODE_END);
    rd = get_range(raw_instruction, RD_START, RD_END);
    immediate = (get_range(raw_instruction, IMM_J_START_1, IMM_J_END_1)) | (get_range(raw_instruction, IMM_J_START_2, IMM_J_END_2) << 5);
    encoding_type = J_TYPE;
    encoding = raw_instruction;
}

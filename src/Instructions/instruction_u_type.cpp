#include "instruction_u_type.hpp"
#include "helper.hpp"
#include "defines.hpp"

void Instruction_U_Type::decode(uint32_t raw_instruction){
    opcode = get_range(raw_instruction, OPCODE_START, OPCODE_END); 
    rd = get_range(raw_instruction, RD_START, RD_END);
    immediate = get_range(raw_instruction, IMM_U_START, IMM_U_END);
    encoding_type = U_TYPE;
    encoding = raw_instruction;
}
#include "instruction_r_type.hpp"

void Instruction_R_Type::decode(uint32_t raw_instruction){
    opcode = get_range(raw_instruction, OPCODE_START, OPCODE_END);
    rd = get_range(raw_instruction, RD_START, RD_END);
    funct3 = get_range(raw_instruction, FUNCT3_START, FUNCT3_END);
    rs1 = get_range(raw_instruction, RS1_START, RS1_END);
    rs2 = get_range(raw_instruction, RS2_START, RS2_END);
    funct7 = get_range(raw_instruction, FUNCT7_START, FUNCT7_END);
    encoding_type = R_TYPE;
    encoding = raw_instruction;
}

void Instruction_R_Type::execute(){
    switch(instruction_type){
        case ADD:
            result = get_rs1() + get_rs2();
            break;
        case SUB:
            result = get_rs1() - get_rs2();
            break;
        case AND:
            result = get_rs1() & get_rs2();
            break;
        case OR:
            result = get_rs1() | get_rs2();
            break;
        case XOR:
            result = get_rs1() ^ get_rs2();
            break;
        case SLL:
            result = get_rs1() << (get_rs2() & 0x1F);
            break;
        case SRL:
            result = get_rs1() >> (get_rs2() & 0x1F);
            break;
        case SRA:
            result = static_cast<int32_t>(get_rs1()) >> (get_rs2() & 0x1F);
            break;
        case SLT:
            result = (static_cast<int32_t>(get_rs1()) < static_cast<int32_t>(get_rs2())) ? 1 : 0;
            break;
        case SLTU:
            result = (get_rs1() < get_rs2()) ? 1 : 0;
            break;
        default:
            // Handle unknown instruction type
            break;
    }
}
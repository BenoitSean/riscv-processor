#include "decode.hpp"
#include "logging.hpp"


Instruction* Decoder::decode(uint32_t raw_instruction) {
    uint8_t opcode = get_range(raw_instruction, 0, 6);
    InstructionEncodingType encoding_type = getInstructionEncodingType(opcode);
    Instruction* instruction = nullptr;
    InstructionType instruction_type = INVALID;

    switch (encoding_type) {
        case R_TYPE:
            instruction = new Instruction_R_Type();
            break;
        case I_TYPE:
            instruction = new Instruction_I_Type();
            break;
        case S_TYPE:
            instruction = new Instruction_S_Type();
            break;
        case U_TYPE:
            instruction = new Instruction_U_Type();
            break;
        case B_TYPE:
            instruction = new Instruction_B_Type();
            break;
        case J_TYPE:
            instruction = new Instruction_J_Type();
            break;
        default:
            log_error("Unknown instruction encoding type");
            return nullptr;
    }

    instruction->decode(raw_instruction);
    instruction_type = decodeInstructionType(opcode, instruction->get_funct3(), instruction->get_funct7());
    instruction->setInstructionType(instruction_type);

    return instruction;
}



InstructionEncodingType Decoder::getInstructionEncodingType(uint8_t opcode) {
    switch (opcode) {
        case 0b0110011: return R_TYPE; // R-type
        case 0b0010011: // I-type (arithmetic)
        case 0b0000011: // I-type (load)
        case 0b1100111: // I-type (JALR)
        case 0b1110011: // I-type (ECALL/EBREAK)
            return I_TYPE;
        case 0b0100011: return S_TYPE; // S-type
        case 0b1100011: return B_TYPE; // B-type
        case 0b0110111: // U-type (LUI)
        case 0b0010111: // U-type (AUIPC)
            return U_TYPE;
        case 0b1101111: return J_TYPE; // J-type (JAL)
        default: return UNKNOWN_TYPE; // Invalid opcode
    }
}

InstructionType Decoder::decodeInstructionType(uint8_t opcode, uint8_t funct3, uint8_t funct7) {
    switch (opcode) {
        case 0b0110011: // R-type
            switch (funct3) {
                case 0b000: return (funct7 == 0b0000000) ? ADD : (funct7 == 0b0100000) ? SUB : INVALID;
                case 0b001: return SLL;
                case 0b010: return SLT;
                case 0b011: return SLTU;
                case 0b100: return XOR;
                case 0b101: return (funct7 == 0b0000000) ? SRL : (funct7 == 0b0100000) ? SRA : INVALID;
                case 0b110: return OR;
                case 0b111: return AND;
                default: return INVALID;
            }
        case 0b0010011: // I-type (arithmetic)
            switch (funct3) {
                case 0b000: return ADDI;
                case 0b010: return SLTI;
                case 0b011: return SLTIU;
                case 0b100: return XORI;
                case 0b110: return ORI;
                case 0b111: return ANDI;
                case 0b001: return SLLI; // Note: funct7 should be checked for shift instructions
                case 0b101: return (funct7 == 0b0000000) ? SRLI : (funct7 == 0b0100000) ? SRAI : INVALID;
                default: return INVALID;
            }
        case 0b0000011: // I-type (load)
            switch (funct3) {
                case 0b000: return LB;
                case 0b001: return LH;
                case 0b010: return LW;
                case 0b100: return LBU;
                case 0b101: return LHU;
                default: return INVALID;
            }
        case 0b0100011: // S-type
            switch (funct3) {
                case 0b000: return SB;
                case 0b001: return SH;
                case 0b010: return SW;
                default: return INVALID;
            }
        case 0b1100011: // B-type
            switch (funct3) {
                case 0b000: return BEQ;
                case 0b001: return BNE;
                case 0b100: return BLT;
                case 0b101: return BGE;
                case 0b110: return BLTU;
                case 0b111: return BGEU;
                default: return INVALID;
            }
        case 0b0110111: return LUI; // U-type
        case 0b0010111: return AUIPC; // U-type
        case 0b1101111: return JAL; // J-type
        case 0b1100111: return JALR; // I-type
        case 0b1110011: // I-type (system)
            if (funct3 == 0b000) return ECALL; // ECALL or EBREAK based on immediate
            else return INVALID;
        default: return INVALID;
    }
};
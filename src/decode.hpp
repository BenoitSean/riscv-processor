#include "instructions_interface.hpp"
#include "enums.hpp"

class Decoder {
    public:
        Instruction* decode(uint32_t raw_instruction);
        InstructionEncodingType getInstructionEncodingType(uint8_t opcode);
        InstructionType decodeInstructionType(uint8_t opcode, uint8_t funct3, uint8_t funct7);
};






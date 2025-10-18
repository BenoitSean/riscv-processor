#include "decode.hpp"
#include "logging.hpp"



int main() {
    // Example raw instruction: ADD x1, x2, x3
    uint32_t raw_instruction = 0b00000000001100010000000010110011; // opcode=0b0110011, funct3=0b000, funct7=0b0000000

    Decoder decoder;
    Instruction* instruction = decoder.decode(raw_instruction);

    ASSERT(instruction != nullptr, "Decoded instruction is null");
    ASSERT(instruction->getInstructionType() == ADD, "Instruction type mismatch");
    ASSERT(instruction->get_rd() == 1, "rd mismatch");
    ASSERT(instruction->get_rs1() == 2, "rs1 mismatch");
    ASSERT(instruction->get_rs2() == 3, "rs2 mismatch");

    delete instruction; // Clean up dynamically allocated memory
}
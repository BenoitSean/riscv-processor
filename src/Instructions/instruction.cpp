#include "instruction.hpp"
#include "helper.hpp"
#include "defines.hpp"
#include "enumsToString.hpp"
#include "enums.hpp"

std::string Instruction::getString(){
    std::string result = "Instruction Encoding: ";
    result += "Opcode: " + std::to_string(opcode) + ", ";
    result += "Encoding: " + std::to_string(encoding) + ", ";
    result += "Type: " + std::string(InstructionEncodingTypeToString(encoding_type)) + ", ";
    if(rd_valid()) result += "rd: " + std::to_string(get_rd()) + ", ";
    if(rs1_valid()) result += "rs1: " + std::to_string(get_rs1()) + ", ";
    if(rs2_valid()) result += "rs2: " + std::to_string(get_rs2()) + ", ";
    if(immediate_valid()) result += "immediate: " + std::to_string(get_immediate()) + ", ";
    if(funct3_valid()) result += "funct3: " + std::to_string(get_funct3()) + ", ";
    if(funct7_valid()) result += "funct7: " + std::to_string(get_funct7()) + ", ";

    // Remove trailing comma and space if present
    if(result.size() > 2 && result.substr(result.size() - 2) == ", ") {
        result = result.substr(0, result.size() - 2);
    }

    return result;
}


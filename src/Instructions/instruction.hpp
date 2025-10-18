#pragma once

#include <cinttypes>
#include <string>
#include "enums.hpp"




class Instruction {
    protected:
        uint8_t opcode;
        uint32_t result;
        uint32_t encoding;
        InstructionEncodingType encoding_type;
        InstructionType instruction_type;
    public:
        Instruction() : opcode(0), result(0), encoding(0), encoding_type(UNKNOWN_TYPE), instruction_type(INVALID) {}
        virtual void decode(uint32_t raw_instruction) = 0;
        InstructionEncodingType getEncodingType(){ return encoding_type; }
        InstructionType getInstructionType(){ return instruction_type; }
        void setInstructionType(InstructionType type){ instruction_type = type; }
        uint8_t getOpcode(){ return opcode; }
        std::string getString();
        virtual bool rd_valid(){ return false; }
        virtual bool rs1_valid(){ return false; }
        virtual bool rs2_valid(){ return false; }
        virtual bool immediate_valid(){ return false; }
        virtual bool funct3_valid(){ return false; }
        virtual bool funct7_valid(){ return false; }
        virtual uint8_t get_rd(){ return 0; }
        virtual uint8_t get_rs1(){ return 0; }
        virtual uint8_t get_rs2(){ return 0; }
        virtual uint32_t get_immediate(){ return 0; }
        virtual uint8_t get_funct3(){ return 0; }
        virtual uint8_t get_funct7(){ return 0; }
        virtual uint32_t getEncoding(){ return encoding; }
        virtual void execute(){}
};






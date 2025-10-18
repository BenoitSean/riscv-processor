#pragma once
#include <cinttypes>

class Register {
    private:
        uint32_t value;
    public:
        Register() : value(0) {}
        uint32_t get() const { return value; }
        void set(uint32_t val) { value = val; }
        bool isReady() const { return true; } // Placeholder for future use
};
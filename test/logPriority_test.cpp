

#include "../src/logging.hpp"


int main(){
    try {
        ASSERT(0, "Failure");
        exit(1); // Should not reach here
    } catch (...) {
        // Handle the assertion failure
    }
}
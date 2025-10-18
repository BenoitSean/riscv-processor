#include <vector>
#include <cinttypes>

class dataType{
    private:
        std::vector<bool> data;
        uint8_t size;
    public:
        dataType(uint32_t data, uint8_t size);
        ~dataType();
        dataType range(uint8_t start, uint8_t end);
        
};
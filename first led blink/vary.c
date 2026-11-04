#include "stm32f4xx.h"

int main(void) {
    // 'static const' ensures it is stored in Flash, not on the local stack
     
uint8_t able[256] = { [0 ... 255] = 0 }; 

    while (1) {
        // Your main loop code
    }
}

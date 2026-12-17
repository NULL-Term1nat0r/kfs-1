#include <stdio.h>
#include <stdint.h>

void fill_bitmap(uint8_t *bitmap){
        for(int i = 0; i < 16; i++){
                bitmap[i] = 0;
        }
}

void set_bit(uint8_t *bitmap, uint8_t index){

        uint8_t mask = 32;
        bitmap[index / 8] |= 1 << (index % 8);
}

uint8_t test_bit(uint8_t *bitmap, uint8_t index){
        return ((bitmap[index / 8]) >> (index % 8) & 1);
}

int main(){

        uint8_t bitmap[16];

        fill_bitmap(bitmap);
        set_bit(bitmap, 13);

        printf("test: %i\n", test_bit(bitmap, 13));
        printf("test: %i\n", test_bit(bitmap, 13));
        // printf("test: %i\n", test);
}
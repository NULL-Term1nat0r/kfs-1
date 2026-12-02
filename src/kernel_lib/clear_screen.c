void clear_screen(volatile unsigned short *vga){
    for(int i = 0; i < 80 *25; i++){
        vga[i] = 0x0F << 8 | ' ';
    }
}
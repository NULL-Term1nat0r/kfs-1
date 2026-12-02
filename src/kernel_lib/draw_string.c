void draw_string(volatile unsigned short *vga, char *str, int *index){
    while(*str != '\0'){
        if(*str == '\n')
            (*index) += 80 - *index % 80;
        else {

            vga[*index] = (0x0F << 8) | *str;
            (*index)++;
        }
        str++;
    }
}
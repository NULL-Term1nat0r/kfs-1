

int ft_strcmp(char *str_1, char *str_2){
        int i = 0;
        while (str_1[i] != 0 && str_2[i] != 0){
                if(str_1[i] != str_2[i])
                        return str_1[i] - str_2[i];
                i++;
        }
        return str_1[i] - str_2[i];
}
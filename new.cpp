#include<stdio.h>
void func (char * ptr) {

if (*ptr && *ptr !=' ') { 

func(ptr +1);
*ptr = *(ptr +1);
putchar (*ptr);

}

}

int main () {

char arr [] = "Gate2024";

func (arr);

return 0;

}

#include<stdio.h>

int main(){
  int num = 10;
  char ch = 'A';
  char str[] = "Hello";

  int *ptr_num = &num;
  char *ptr_ch = &ch;
  char *ptr_str = str;

  printf("Int address : %p\n", (void *)ptr_num);
  printf("char address : %p\n", (void *)ptr_ch);
  printf("string address : %p\n", (void *)ptr_str);

  return 0;
}

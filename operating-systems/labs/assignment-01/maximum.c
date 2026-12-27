#include<stdio.h>

int main(){
  int a,b;
  int *p1 = &a;
  int *p2 = &b;

  printf("Enter two numbers: ");
  scanf("%d %d", p1, p2);

  if (*p1 > *p2) {
        printf("Maximum number = %d\n", *p1);
    } else if (*p2 > *p1) {
        printf("Maximum number = %d\n", *p2);
    } else {
        printf("Both numbers are equal.\n");
    }

  return 0;
}

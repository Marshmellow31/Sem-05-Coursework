#include<stdio.h>

int main(){
  int a,b,sum;
  int *p1 = &a;
  int *p2 = &b;

  printf("Enter two integers :");
  scanf("%d %d", p1, p2);

  sum = *p1 + *p2;

  printf("sum = %d\n",sum);


  return 0;
}

#include <stdio.h>
static double ap(double a,char op,double b){if(op=='+')return a+b;if(op=='-')return a-b;if(op=='*')return a*b;return a/b;}
int main(){char line[8192];while(fgets(line,sizeof(line),stdin)){double n1,n2,n3;char o1,o2;if(sscanf(line,"%lf %c %lf %c %lf",&n1,&o1,&n2,&o2,&n3)==5){double r;if(o1=='*'||o1=='/'||o2=='+'||o2=='-')r=ap(ap(n1,o1,n2),o2,n3);else r=ap(n1,o1,ap(n2,o2,n3));printf("%g\n",r);}}return 0;}

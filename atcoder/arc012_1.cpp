#include <cstdio>
#include <cstring>
int main(){char s[32];scanf("%31s",s);const char*d[7]={"Monday","Tuesday","Wednesday","Thursday","Friday","Saturday","Sunday"};
int v[7]={5,4,3,2,1,0,0};for(int i=0;i<7;i++)if(!strcmp(s,d[i])){printf("%d\n",v[i]);return 0;}
printf("0\n");return 0;}

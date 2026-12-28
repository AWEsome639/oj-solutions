#include<cstdio>
int main(){int y;while(~scanf("%d",&y)){int k=y-2000,d=k*365+(k+3)/4-(k+99)/100+(k+399)/400,L=y%4<1&&(y%100||y%400<1);printf("%c\n","23222112221111"[d%7*2+L]);}}
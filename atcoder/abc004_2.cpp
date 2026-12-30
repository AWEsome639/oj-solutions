#include <cstdio>
int main(){char c[4][5];
 for(int i=0;i<4;i++)for(int j=0;j<4;j++)scanf(" %c",&c[i][j]);
 for(int i=3;i>=0;i--){for(int j=3;j>=0;j--){putchar(c[i][j]);if(j)putchar(' ');}putchar('\n');}
 return 0;}

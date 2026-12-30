#include <cstdio>
int main(){int n;if(scanf("%d",&n)!=1)return 0;const char*r = n<=59?"Bad":(n<=89?"Good":(n<=99?"Great":"Perfect"));printf("%s\n",r);return 0;}

#include<stdio.h>
int main(){int t,n,i;scanf("%d",&t);while(t--){scanf("%d",&n);if(!n)puts("NOT POSSIBLE");else for(i=n-1;i>=0;i--)printf(i?"%d ":"%d\n",i);}}

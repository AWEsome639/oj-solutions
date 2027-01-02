#include <bits/stdc++.h>
int main(){int A,B;if(scanf("%d %d",&A,&B)!=2)return 0;
for(int i=1;i*i<=100;i++)if(100%i==0){if(i>=A&&i<=B){printf("Yes\n");return 0;}
 int j=100/i;if(j>=A&&j<=B){printf("Yes\n");return 0;}}
printf("No\n");return 0;}

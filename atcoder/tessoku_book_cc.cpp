#include <bits/stdc++.h>
int main(){char s[20];if(scanf("%s",s)!=1)return 0;int n=strlen(s),v=0;
for(int i=0;i<n;i++)v=v*2+(s[i]-'0');
printf("%d\n",v);return 0;}

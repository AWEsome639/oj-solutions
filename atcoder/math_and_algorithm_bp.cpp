#include <bits/stdc++.h>
int main(){int N;char buf[500005];if(scanf("%d %s",&N,buf)!=2)return 0;
int bal=0;bool ok=true;
for(int i=0;i<N;i++){bal+=(buf[i]=='(')?1:-1;if(bal<0)ok=false;}
if(bal!=0)ok=false;
printf(ok?"Yes\n":"No\n");return 0;}

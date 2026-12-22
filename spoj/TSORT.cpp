#include <bits/stdc++.h>
using namespace std;
static int cnt[1000005];
int main(){int t;if(scanf("%d",&t)!=1)return 0;for(int i=0;i<t;i++){int x;scanf("%d",&x);cnt[x]++;}string out;out.reserve((size_t)t*8+16);char num[16];for(int v=0;v<=1000000;v++){for(int k=0;k<cnt[v];k++){int len=sprintf(num,"%d\n",v);out.append(num,len);}}fwrite(out.data(),1,out.size(),stdout);return 0;}

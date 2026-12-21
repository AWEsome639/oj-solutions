#include <bits/stdc++.h>
using namespace std;
int main(){int T;scanf("%d",&T);while(T--){int N;char buf[200005];scanf("%d %s",&N,buf);long long ones=0,cur=0,best=0;for(int i=0;i<N;i++){if(buf[i]=='1'){ones++;cur++;}else cur--;if(cur<0)cur=0;if(cur>best)best=cur;}printf("%lld\n",ones-best);}}

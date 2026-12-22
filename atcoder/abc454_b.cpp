#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;vector<int>cnt(M+1,0);for(int i=0;i<N;i++){int f;scanf("%d",&f);cnt[f]++;}int d=0;for(int j=1;j<=M;j++)if(cnt[j])d++;puts(d==N?"Yes":"No");puts(d==M?"Yes":"No");return 0;}

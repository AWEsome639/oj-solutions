#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M,K; if(scanf("%d %d %d",&N,&M,&K)!=3) return 0;
    vector<int> s(N+1);
    for(int i=1;i<=N;i++) scanf("%d",&s[i]);
    for(int j=0;j<M;j++){ int p,v; scanf("%d %d",&p,&v); s[p]=v; }
    int cnt=0; for(int i=1;i<=N;i++) if(s[i]<K) cnt++;
    printf("%d\n",cnt);
    return 0;
}

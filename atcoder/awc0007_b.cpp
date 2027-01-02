#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,K; if(scanf("%d %d",&N,&K)!=2) return 0;
    vector<vector<string>> s(N);
    vector<unordered_set<string>> hs(N);
    for(int i=0;i<N;i++){ int m; scanf("%d",&m); s[i].resize(m); for(int j=0;j<m;j++){ char buf[32]; scanf("%31s",buf); s[i][j]=buf; hs[i].insert(s[i][j]); } }
    long long cnt=0;
    for(int i=0;i<N;i++) for(int j=i+1;j<N;j++){
        int c=0;
        for(auto &w : s[i]) if(hs[j].count(w)){ if(++c>=K) break; }
        if(c>=K) cnt++;
    }
    printf("%lld\n",cnt);
    return 0;
}

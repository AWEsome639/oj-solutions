#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<int> A(N);
    for(int i=0;i<N;i++) scanf("%d",&A[i]);
    vector<int> cnt(N,0);
    for(int i=0;i<N;i++) cnt[A[i]]++;
    long long lessCnt=0;
    for(int v=0;v<N;v++){
        if(cnt[v]>0 && (long long)v > lessCnt){ printf("No\n"); return 0; }
        lessCnt += cnt[v];
    }
    list<int> L;
    auto cur = L.end();
    long long ci=0;
    for(int v=0;v<N;v++){
        if(cnt[v]==0) continue;
        while(ci<v){ ++cur; ++ci; }
        while(ci>v){ --cur; --ci; }
        for(int k=0;k<cnt[v];k++) L.insert(cur, v);
        ci += cnt[v];
    }
    printf("Yes\n");
    bool first=true;
    for(int x: L){ if(!first) printf(" "); printf("%d",x); first=false; }
    printf("\n");
    return 0;
}

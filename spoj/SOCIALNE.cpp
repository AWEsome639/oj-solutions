#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        char buf[64];
        scanf("%s",buf);
        string first=buf;
        int M=first.size();
        vector<string> mat(M);
        mat[0]=first;
        for(int i=1;i<M;i++){ scanf("%s",buf); mat[i]=buf; }
        vector<unsigned long long> adj(M,0);
        for(int i=0;i<M;i++)
            for(int j=0;j<M;j++)
                if(mat[i][j]=='Y') adj[i]|=(1ULL<<j);
        unsigned long long allMask = (M==64)?~0ULL:((1ULL<<M)-1);
        int bestId=0, bestCnt=-1;
        for(int i=0;i<M;i++){
            unsigned long long reach=0;
            unsigned long long a=adj[i];
            while(a){
                int k=__builtin_ctzll(a);
                a &= a-1;
                reach |= adj[k];
            }
            unsigned long long cand = reach & ~adj[i] & ~(1ULL<<i) & allMask;
            int c=__builtin_popcountll(cand);
            if(c>bestCnt){ bestCnt=c; bestId=i; }
        }
        printf("%d %d\n", bestId, bestCnt);
    }
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M;
    int tc=0;
    while(scanf("%d %d",&N,&M)==2 && (N||M)){
        tc++;
        vector<long long> cnt(M,0);
        cnt[0]=N;
        long long turns=0;
        while(true){
            turns++;
            if(M>=1 && cnt[M-1]>=2) break;
            vector<long long> nxt=cnt;
            for(int c=M-1;c>=0;c--){
                long long k=cnt[c]/2;
                if(k==0) continue;
                if(c==0){
                    nxt[0]-=k;
                    nxt[1]+=k;
                } else {
                    nxt[c]-=2*k;
                    nxt[0]+=k;
                    if(c+1<M) nxt[c+1]+=k;
                }
            }
            cnt.swap(nxt);
        }
        printf("Case %d: %lld\n", tc, turns);
    }
    return 0;
}

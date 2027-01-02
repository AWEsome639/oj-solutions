#include <bits/stdc++.h>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        long long N; int M;
        scanf("%lld %d",&N,&M);
        vector<unsigned long long> A(M);
        for(int i=0;i<M;i++) scanf("%llu",&A[i]);
        unsigned long long S=0, best=0, pw=(1ULL<<(M-1));
        for(int b=M-1;b>=0;b--){
            S = (b==M-1) ? A[b] : (S*2ULL + A[b]);
            unsigned long long need=(S + (unsigned long long)N - 1)/(unsigned long long)N;
            unsigned long long term=need*pw;
            if(term>best) best=term;
            pw >>= 1;
        }
        printf("%llu\n",best);
    }
    return 0;
}

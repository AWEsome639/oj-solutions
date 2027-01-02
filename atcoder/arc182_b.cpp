#include <bits/stdc++.h>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        long long N; int K; scanf("%lld %d",&N,&K);
        long long leaves = 1LL<<(K-1);
        vector<long long> sel;
        if(N >= leaves){
            for(long long v=leaves; v<(leaves<<1); ++v) sel.push_back(v);
        }else{
            vector<array<long long,3>> st;
            st.push_back({1,(long long)(K-1),N});
            while(!st.empty()){
                long long node=st.back()[0], h=st.back()[1], n=st.back()[2]; st.pop_back();
                if(n<=0) continue;
                if(h==0){ sel.push_back(node); continue; }
                if(n >= (1LL<<h)){
                    for(long long v=node<<h; v<((node+1)<<h); ++v) sel.push_back(v);
                }else{
                    long long a=(n+1)/2, b=n/2;
                    st.push_back({2*node, h-1, a});
                    st.push_back({2*node+1, h-1, b});
                }
            }
        }
        string out; out.reserve((size_t)N*12);
        for(long long i=0;i<N;i++){
            long long v = sel[(size_t)(i < (long long)sel.size() ? i : 0)];
            out += to_string(v);
            out += (i+1==N?'\n':' ');
        }
        fwrite(out.data(),1,out.size(),stdout);
    }
    return 0;
}

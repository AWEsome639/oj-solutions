#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

ull pref(ull K){
    if(K==0) return 0;
    ull n=K+1, s=0;
    for(int b=0; b<64; ++b){
        ull half=1ULL<<b;
        if(half>n) break;
        ull full=half<<1;
        s += (n/full)*half;
        ull r=n%full;
        if(r>half) s+=r-half;
    }
    return s;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; cin>>T;
    while(T--){
        ull N; cin>>N;
        ull lo=0, hi=N;
        while(lo<hi){
            ull mid=lo+(hi-lo+1)/2;
            if(pref(mid)<=N) lo=mid; else hi=mid-1;
        }
        if(pref(lo)==N) cout<<(long long)lo<<"\n";
        else cout<<"Does Not Exist.\n";
    }
    return 0;
}

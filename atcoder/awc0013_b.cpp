#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M; if(scanf("%d %d",&N,&M)!=2) return 0;
    unordered_set<long long> st; st.reserve(M*2+10);
    for(int i=0;i<M;i++){ long long a,b; scanf("%lld %lld",&a,&b); st.insert(a*(N+1LL)+b); }
    long long cnt=0;
    for(auto &key : st){
        long long a = key/(N+1), b = key%(N+1);
        if(a<b && st.count(b*(N+1LL)+a)) cnt++;
    }
    printf("%lld\n",cnt);
    return 0;
}

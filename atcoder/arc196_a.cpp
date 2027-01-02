#include <bits/stdc++.h>
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    std::vector<long long> a(N+1);
    for(int i=1;i<=N;i++) scanf("%lld",&a[i]);
    // prefix bound P[k] for even prefix length k
    std::vector<long long> P(N+1,0), R(N+2,0);
    {
        std::priority_queue<long long> L;                        // max-heap: lower half
        std::priority_queue<long long, std::vector<long long>, std::greater<long long>> U; // min-heap: upper half
        long long sL=0, sU=0;
        for(int k=1;k<=N;k++){
            long long x=a[k];
            if(L.empty() || x <= L.top()){ L.push(x); sL+=x; }
            else { U.push(x); sU+=x; }
            // rebalance sizes to m each where 2m = k
            long long m = k/2;
            while((long long)L.size() > m){ long long v=L.top(); L.pop(); sL-=v; U.push(v); sU+=v; }
            while((long long)L.size() < m){ long long v=U.top(); U.pop(); sU-=v; L.push(v); sL+=v; }
            while(!U.empty() && !L.empty() && L.top() > U.top()){
                long long vl=L.top(); L.pop(); sL-=vl;
                long long vu=U.top(); U.pop(); sU-=vu;
                L.push(vu); sL+=vu; U.push(vl); sU+=vl;
            }
            if(k%2==0) P[k]=sU-sL;
        }
    }
    {
        std::priority_queue<long long> L;
        std::priority_queue<long long, std::vector<long long>, std::greater<long long>> U;
        long long sL=0, sU=0;
        for(int k=1;k<=N;k++){
            long long x=a[N-k+1];
            if(L.empty() || x <= L.top()){ L.push(x); sL+=x; }
            else { U.push(x); sU+=x; }
            long long m = k/2;
            while((long long)L.size() > m){ long long v=L.top(); L.pop(); sL-=v; U.push(v); sU+=v; }
            while((long long)L.size() < m){ long long v=U.top(); U.pop(); sU-=v; L.push(v); sL+=v; }
            while(!U.empty() && !L.empty() && L.top() > U.top()){
                long long vl=L.top(); L.pop(); sL-=vl;
                long long vu=U.top(); U.pop(); sU-=vu;
                L.push(vu); sL+=vu; U.push(vl); sU+=vl;
            }
            if(k%2==0) R[k]=sU-sL;
        }
    }
    if(N%2==0){ printf("%lld\n", P[N]); return 0; }
    long long best=0;
    for(int s=1;s<=N;s+=2){   // leftover at 1-based odd position s
        long long val = P[s-1] + R[N-s];
        if(val>best) best=val;
    }
    printf("%lld\n", best);
    return 0;
}

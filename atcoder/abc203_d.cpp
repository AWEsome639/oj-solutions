#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,K;
    if(!(cin>>N>>K)) return 0;
    int NN=N*N;
    vector<int> A(NN);
    for(int i=0;i<NN;++i) scanf("%d",&A[i]);
    const int W=N+1;
    static int pref[801*801];
    long long half = (long long)K*K/2;
    auto ok = [&](int x)->bool{
        for(int i=0;i<W;++i) pref[i]=0;
        for(int i=0;i<N;++i){
            int base=(i+1)*W, prev=i*W;
            pref[base]=0;
            for(int j=0;j<N;++j){
                pref[base+j+1] = pref[prev+j+1] + pref[base+j] - pref[prev+j] + (A[i*N+j] > x ? 1 : 0);
            }
        }
        for(int i=0;i+K<=N;++i){
            const int r1=(i+K)*W, r0=i*W;
            for(int j=0;j+K<=N;++j){
                int c = pref[r1+j+K] - pref[r0+j+K] - pref[r1+j] + pref[r0+j];
                if((long long)c <= half) return true;
            }
        }
        return false;
    };
    int lo=0, hi=1000000000;
    while(lo<hi){
        int mid=(int)(((long long)lo+hi)/2);
        if(ok(mid)) hi=mid; else lo=mid+1;
    }
    printf("%d\n",lo);
    return 0;
}

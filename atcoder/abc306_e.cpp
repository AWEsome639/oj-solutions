#include <bits/stdc++.h>
using namespace std;
long long A[500005];
int main(){
    int N,K,Q; scanf("%d %d %d",&N,&K,&Q);
    multiset<long long> hi, lo;
    for(int i=0;i<N;i++){ A[i]=0; lo.insert(0); }
    long long sum=0;
    for(int q=0;q<Q;q++){
        int x; long long y; scanf("%d %lld",&x,&y);
        x--;
        long long old=A[x]; A[x]=y;
        auto it=hi.find(old);
        if(it!=hi.end()){ hi.erase(it); sum-=old; }
        else { auto jt=lo.find(old); if(jt!=lo.end()) lo.erase(jt); }
        lo.insert(y);
        while((int)hi.size()<K && !lo.empty()){
            auto jt=prev(lo.end()); long long v=*jt; lo.erase(jt); hi.insert(v); sum+=v;
        }
        while(!hi.empty() && !lo.empty() && *lo.rbegin() > *hi.begin()){
            long long v=*lo.rbegin(); lo.erase(prev(lo.end()));
            long long w=*hi.begin(); hi.erase(hi.begin());
            hi.insert(v); lo.insert(w); sum+=v-w;
        }
        printf("%lld\n",sum);
    }
    return 0;
}

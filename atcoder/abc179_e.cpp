#include <bits/stdc++.h>
using namespace std;
int main(){
    long long N; int X, M;
    if(scanf("%lld %d %d",&N,&X,&M)!=3) return 0;
    vector<int> seen(M,-1);
    vector<long long> seq;
    vector<long long> pre(1,0);
    long long cur=X;
    long long i=0;
    while(i<N && seen[(size_t)cur]==-1){
        seen[(size_t)cur]=(int)i;
        seq.push_back(cur);
        pre.push_back(pre.back()+cur);
        cur = (cur*cur)%M;
        i++;
    }
    if(i==N){ printf("%lld\n",pre[(size_t)N]); return 0; }
    int pos=seen[(size_t)cur];
    long long cycLen=i-pos;
    long long cycSum=pre[(size_t)i]-pre[(size_t)pos];
    long long rem=N-i;
    long long ans=pre[(size_t)i];
    ans += (rem/cycLen)*cycSum;
    long long extra=rem%cycLen;
    ans += pre[(size_t)(pos+extra)]-pre[(size_t)pos];
    printf("%lld\n",ans);
    return 0;
}

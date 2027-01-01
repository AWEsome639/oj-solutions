#include <bits/stdc++.h>
using namespace std;
int N,M,K,sz;
vector<int> cntB;
vector<long long> sumB;
vector<long long> vals;
void addCnt(int i,int d){ for(i++; i<=sz; i+=i&-i) cntB[i]+=d; }
int getCnt(int i){ int s=0; for(i++; i>0; i-=i&-i) s+=cntB[i]; return s; }
void addSum(int i,long long d){ for(i++; i<=sz; i+=i&-i) sumB[i]+=d; }
long long getSum(int i){ long long s=0; for(i++; i>0; i-=i&-i) s+=sumB[i]; return s; }
int main(){
    if(scanf("%d %d %d",&N,&M,&K)!=3) return 0;
    vector<long long> A(N);
    for(int i=0;i<N;i++) scanf("%lld",&A[i]);
    vals=A; sort(vals.begin(),vals.end()); vals.erase(unique(vals.begin(),vals.end()),vals.end());
    sz=(int)vals.size();
    cntB.assign(sz+1,0); sumB.assign(sz+1,0);
    auto idx=[&](long long v){ return (int)(lower_bound(vals.begin(),vals.end(),v)-vals.begin()); };
    auto put=[&](long long v,int d){ int p=idx(v); addCnt(p,d); addSum(p,(long long)d*v); };
    for(int i=0;i<M;i++) put(A[i],1);
    vector<long long> out;
    for(int i=0;i+M<=N;i++){
        if(i>0){ put(A[i-1],-1); put(A[i+M-1],1); }
        // find smallest position p with prefix count >= K
        int pos=0,need=K,acc=0;
        for(int step=1<<19; step>0; step>>=1){
            int np=pos+step;
            if(np<=sz && acc+cntB[np]<need){ pos=np; acc+=cntB[np]; }
        }
        // pos is count-index (0-based) where prefix < K; the target value index is pos
        long long s=getSum(pos-1);
        int c=getCnt(pos-1);
        s += (long long)(K-c)*vals[pos];
        out.push_back(s);
    }
    for(int i=0;i<(int)out.size();i++){ if(i) printf(" "); printf("%lld",out[i]); }
    printf("\n");
    return 0;
}

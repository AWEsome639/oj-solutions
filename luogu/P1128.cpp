#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef unsigned int u32;
typedef unsigned long long u64;
const u32 BASE=1000000000u;
struct Big{
    vector<u32> d;   // 低位在前
    Big(){ d.push_back(1); }         // 初值 1
    Big(u32 x){ if(x==0) d.push_back(0); else d.push_back(x); }
    void mulSmall(u32 m){
        u64 carry=0;
        for(size_t i=0;i<d.size();i++){
            u64 cur=(u64)d[i]*m + carry;
            d[i]=(u32)(cur%BASE); carry=cur/BASE;
        }
        while(carry){ d.push_back((u32)(carry%BASE)); carry/=BASE; }
    }
};
int cmpBig(const Big&A,const Big&B){
    if(A.d.size()!=B.d.size()) return A.d.size()<B.d.size()? -1:1;
    for(int i=(int)A.d.size()-1;i>=0;i--) if(A.d[i]!=B.d[i]) return A.d[i]<B.d[i]? -1:1;
    return 0;
}
int n;
vector<int> primes;
Big best; bool hasBest=false;
Big cur;
void dfs(int idx,int rem,int maxB){
    if(rem==1){
        if(!hasBest || cmpBig(cur,best)<0){ best=cur; hasBest=true; }
        return;
    }
    if(idx>=(int)primes.size()) return;
    if(hasBest && cmpBig(cur,best)>=0) return;
    int p=primes[idx];
    // 枚举 d = e+1，d | rem，2 <= d <= maxB
    vector<int> ds;
    for(int d=2; d<=rem && d<=maxB; d++) if(rem%d==0) ds.push_back(d);
    for(int d:ds){
        Big save=cur;
        for(int t=0;t<d-1;t++) cur.mulSmall((u32)p);
        if(!hasBest || cmpBig(cur,best)<0) dfs(idx+1, rem/d, d);
        cur=save;
    }
}
int main(){
    if(scanf("%d",&n)!=1)return 0;
    if(n==1){ printf("1\n"); return 0; }
    // 前 16 个素数足够（2^16 > 5e4）
    int pr[16]={2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    primes.assign(pr, pr+16);
    dfs(0,n,n);
    // 输出
    printf("%u", best.d.back());
    for(int i=(int)best.d.size()-2;i>=0;i--) printf("%09u", best.d[i]);
    printf("\n");
    return 0;
}

#include <bits/stdc++.h>
#include <numeric>
using namespace std;
static const int MAXA = 1000000;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    vector<int> A(N);
    for(int i=0;i<N;i++) scanf("%d",&A[i]);
    static vector<int> spf;
    spf.assign(MAXA+1,0);
    for(int i=2;i<=MAXA;i++){
        if(spf[i]==0){
            for(long long j=i;j<=MAXA;j+=i) if(spf[j]==0) spf[j]=i;
        }
    }
    vector<int> cnt(MAXA+1,0);
    int g=0;
    for(int i=0;i<N;i++){
        int x=A[i];
        g = (i==0)? x : std::gcd(g,x);
        while(x>1){
            int p=spf[x];
            cnt[p]++;
            while(x%p==0) x/=p;
        }
    }
    bool pairwise=true;
    for(int p=2;p<=MAXA;p++) if(cnt[p]>=2){ pairwise=false; break; }
    if(pairwise) puts("pairwise coprime");
    else if(g==1) puts("setwise coprime");
    else puts("not coprime");
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        long long K; scanf("%lld",&K);
        vector<long long> pw(20,1);
        for(int i=1;i<20;i++) pw[i]=pw[i-1]*9;
        long long cum=0; int L=1;
        while(true){
            long long c=pw[L];
            if(cum+c>=K) break;
            cum+=c; L++;
        }
        long long idx=K-cum-1;
        string s;
        int prev=-1;
        for(int p=0;p<L;p++){
            long long block=pw[L-1-p];
            long long q=idx/block; idx%=block;
            int d;
            if(p==0){ d=(int)q+1; }
            else {
                int cnt=0; d=-1;
                for(int v=0;v<=9;v++){ if(v==prev) continue; if(cnt==q){ d=v; break; } cnt++; }
            }
            s.push_back(char('0'+d));
            prev=d;
        }
        printf("%s\n",s.c_str());
    }
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N; if(scanf("%d",&N)!=1) break;
        if(N==1){ printf("Yes\n1\n"); continue; }
        if(N==2){ printf("No\n"); continue; }
        long long m0=(long long)((sqrt(1.0+4.0*N)-1.0)/2.0);
        long long m=-1;
        for(long long t=max(1LL,m0-3); t<=m0+3; t++) if(t*(t+1)==(long long)N){ m=t; break; }
        vector<long long> A;
        if(m<0){
            for(long long k=1;k<=N-1;k++) A.push_back(k*(k+1));
            A.push_back((long long)N);
        } else if(N==6){
            A = {2,3,8,56,43,1806};
        } else {
            set<long long> S;
            for(long long k=1;k<=N-1;k++) if(k!=m){ A.push_back(k*(k+1)); S.insert(k*(k+1)); }
            long long NN=(long long)N*N;
            bool done=false;
            for(long long i=1;i<=N && !done;i++){
                if(NN%i) continue;
                long long d=i;
                for(int rep=0; rep<2 && !done; rep++){
                    long long dd = (rep==0? d : NN/d);
                    if((N+dd)%2) continue;
                    long long other = NN/dd;
                    if((N+other)%2) continue;
                    long long X=(N+dd)/2, Y=(N+other)/2;
                    if(X==Y) continue;
                    if(X<1||Y<1||X>1000000000LL||Y>1000000000LL) continue;
                    if(S.count(X)||S.count(Y)) continue;
                    A.push_back(X); A.push_back(Y); done=true;
                }
            }
            if(!done){ printf("No\n"); continue; }
        }
        printf("Yes\n");
        for(size_t i=0;i<A.size();i++) printf("%lld%c", A[i], i+1==A.size()?'\n':' ');
    }
    return 0;
}

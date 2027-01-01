#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    if(!(cin>>N)) return 0;
    vector<int> A(N);
    for(int i=0;i<N;i++) cin>>A[i];
    const int A_L=0,C_L=1,R_L=2;
    auto okletter=[&](int x){ return x==A_L||x==C_L; };
    bool ans=false;
    for(int pN1=0;pN1<2 && !ans;pN1++)
    for(int p0=0;p0<2 && !ans;p0++)
    for(int s0=0;s0<3 && !ans;s0++)
    for(int s1=0;s1<3 && !ans;s1++){
        if((A[0]==0) && !(p0||pN1)) continue;
        bool dp[3][3][2];
        memset(dp,0,sizeof(dp));
        dp[s0][s1][p0]=true;
        for(int i=0;i<=N-2;i++){
            bool ndp[3][3][2];
            memset(ndp,0,sizeof(ndp));
            for(int a=0;a<3;a++)for(int b=0;b<3;b++)for(int pi=0;pi<2;pi++){
                if(!dp[a][b][pi]) continue;
                for(int pj=0;pj<2;pj++)for(int c=0;c<3;c++){
                    if(i+2==N && c!=s0) continue;      /* wrap: S_N = S_0 */
                    if(pi==1){
                        if(b!=R_L) continue;
                        if(!okletter(a)||!okletter(c)) continue;
                        if(a==c) continue;
                    }
                    if(A[i+1]==0 && !(pi||pj)) continue;
                    ndp[b][c][pj]=true;
                }
            }
            memcpy(dp,ndp,sizeof(dp));
        }
        /* wrap checks for pair N-1: window (S_{N-1}, S_0, S_1) */
        for(int sn=0;sn<3;sn++)for(int pn=0;pn<2;pn++){
            if(!dp[sn][s0][pn]) continue;
            if(pn!=pN1) continue;
            if(pn==1){
                if(s0!=R_L) continue;
                if(!okletter(sn)||!okletter(s1)) continue;
                if(sn==s1) continue;
            }
            ans=true;
        }
    }
    cout<<(ans?"Yes":"No")<<"\n";
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using ll=long long;
const ll INF= (1LL<<60);
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    for(int tc=1;tc<=T;tc++){
        long long K; int N;
        scanf("%lld %d",&K,&N);
        vector<vector<ll>> a(N, vector<ll>(N)), D(N, vector<ll>(N));
        for(int i=0;i<N;i++) for(int j=0;j<N;j++){
            scanf("%lld",&a[i][j]);
            D[i][j]=a[i][j];
        }
        for(int i=0;i<N;i++) if(D[i][i]>0) D[i][i]=0;
        for(int k=0;k<N;k++) for(int i=0;i<N;i++) for(int j=0;j<N;j++)
            if(D[i][k]<INF && D[k][j]<INF) D[i][j]=min(D[i][j], D[i][k]+D[k][j]);
        auto mul=[&](const vector<vector<ll>>& X, const vector<vector<ll>>& Y){
            vector<vector<ll>> Z(N, vector<ll>(N, INF));
            for(int i=0;i<N;i++) for(int k=0;k<N;k++) if(X[i][k]<INF)
                for(int j=0;j<N;j++) if(Y[k][j]<INF)
                    Z[i][j]=min(Z[i][j], X[i][k]+Y[k][j]);
            return Z;
        };
        vector<vector<ll>> P(N, vector<ll>(N, INF));
        for(int i=0;i<N;i++) P[i][i]=0;
        vector<vector<ll>> base=a;
        long long e=K;
        while(e>0){
            if(e&1) P=mul(P,base);
            e>>=1;
            if(e) base=mul(base,base);
        }
        vector<vector<ll>> R=mul(P,D);
        printf("Region #%d:\n",tc);
        for(int i=0;i<N;i++){
            for(int j=0;j<N;j++){
                if(j) putchar(' ');
                printf("%lld",R[i][j]);
            }
            putchar('\n');
        }
        putchar('\n');
    }
    return 0;
}

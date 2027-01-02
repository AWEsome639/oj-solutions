#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF=(ll)4e18;
int main(){
    int N,M; if(scanf("%d %d",&N,&M)!=2) return 0;
    vector<int> A(M),B(M); vector<ll> C(M);
    vector<vector<ll>> d(N,vector<ll>(N,INF));
    for(int i=0;i<N;i++) d[i][i]=0;
    for(int i=0;i<M;i++){
        scanf("%d %d %lld",&A[i],&B[i],&C[i]);
        --A[i]; --B[i];
        if(C[i]<d[A[i]][B[i]]){ d[A[i]][B[i]]=C[i]; d[B[i]][A[i]]=C[i]; }
    }
    for(int k=0;k<N;k++) for(int i=0;i<N;i++){
        if(d[i][k]>=INF) continue;
        for(int j=0;j<N;j++){
            if(d[k][j]>=INF) continue;
            ll nd=d[i][k]+d[k][j];
            if(nd<d[i][j]) d[i][j]=nd;
        }
    }
    int del=0;
    for(int i=0;i<M;i++){
        int a=A[i],b=B[i];
        bool can=false;
        if(d[a][b]<C[i]) can=true;
        else{
            for(int k=0;k<N && !can;k++){
                if(k==a||k==b) continue;
                if(d[a][k]>=INF||d[k][b]>=INF) continue;
                if(d[a][k]+d[k][b]==C[i]) can=true;
            }
        }
        if(can) del++;
    }
    printf("%d\n",del);
    return 0;
}

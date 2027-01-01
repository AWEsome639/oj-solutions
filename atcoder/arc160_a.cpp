#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long K;
    if(scanf("%d %lld",&N,&K)!=2) return 0;
    vector<int> A(N+1);
    for(int i=1;i<=N;i++) scanf("%d",&A[i]);
    vector<int> bit(N+2,0);
    for(int L=N;L>=1;L--){
        for(int p=A[L];p<=N;p+=p&-p) bit[p]++;
    }
    vector<long long> cBelow(N+2,0), cAbove(N+2,0);
    vector<int> bit2(N+2,0);
    for(int L=N;L>=1;L--){
        int s=0; for(int p=A[L]-1;p>0;p-=p&-p) s+=bit2[p];
        cBelow[L]=s;
        cAbove[L]=(long long)(N-L)-s;
        for(int p=A[L];p<=N;p+=p&-p) bit2[p]++;
    }
    long long nBelow=0; for(int L=1;L<=N;L++) nBelow+=cBelow[L];
    int Lsel=-1,Rsel=-1; bool isA=false;
    if(K<=nBelow){
        long long acc=0; int L=N;
        for(L=1;L<=N;L++){ if(K<=acc+cBelow[L]) break; acc+=cBelow[L]; }
        long long kk=K-acc;
        vector<int> vals; for(int R=L+1;R<=N;R++) if(A[R]<A[L]) vals.push_back(A[R]);
        sort(vals.begin(),vals.end());
        int v=vals[(size_t)(kk-1)];
        Lsel=L;
        for(int R=L+1;R<=N;R++) if(A[R]==v){ Rsel=R; break; }
    } else if(K<=nBelow+(long long)N){
        isA=true;
    } else {
        long long k=K-nBelow-(long long)N;
        long long acc=0; int L=1;
        for(L=N;L>=1;L--){ if(k<=acc+cAbove[L]) break; acc+=cAbove[L]; }
        long long kk=k-acc;
        vector<int> vals; for(int R=L+1;R<=N;R++) if(A[R]>A[L]) vals.push_back(A[R]);
        sort(vals.begin(),vals.end());
        int v=vals[(size_t)(kk-1)];
        Lsel=L;
        for(int R=L+1;R<=N;R++) if(A[R]==v){ Rsel=R; break; }
    }
    vector<int> res(A.begin(),A.end());
    if(!isA) reverse(res.begin()+Lsel, res.begin()+Rsel+1);
    for(int i=1;i<=N;i++) printf("%d%c",res[i], i==N?'\n':' ');
    return 0;
}

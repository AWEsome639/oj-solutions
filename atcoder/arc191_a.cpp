#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M;
    if(scanf("%d %d",&N,&M)!=2) return 0;
    static char bs[1000006], bt[1000006];
    scanf("%s",bs); scanf("%s",bt);
    vector<int> res(N);
    for(int i=0;i<N;i++) res[i]=bs[i]-'0';
    vector<int> U;
    for(int i=0;i+1<M;i++) U.push_back(bt[i]-'0');
    sort(U.begin(),U.end(),greater<int>());
    int f=bt[M-1]-'0';
    size_t ptr=0; bool fUsed=false;
    for(int j=0;j<N;j++){
        int best=-1, kind=-1;
        if(ptr<U.size()){ best=U[ptr]; kind=0; }
        if(!fUsed && f>best){ best=f; kind=1; }
        if(best>res[j]){
            res[j]=best;
            if(kind==0) ptr++; else fUsed=true;
        }
    }
    if(!fUsed){
        int p=-1;
        for(int q=0;q<N && p<0;q++) if(res[q]<f) p=q;
        for(int q=0;q<N && p<0;q++) if(res[q]==f) p=q;
        if(p<0) p=N-1;
        res[p]=f;
    }
    string out; out.reserve(N);
    for(int i=0;i<N;i++) out.push_back(char('0'+res[i]));
    printf("%s\n",out.c_str());
    return 0;
}

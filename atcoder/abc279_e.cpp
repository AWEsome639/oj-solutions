#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M;
    if(scanf("%d %d",&N,&M)!=2) return 0;
    vector<int> A(M);
    for(int i=0;i<M;i++) scanf("%d",&A[i]);
    vector<int> cur(N+1);
    for(int j=1;j<=N;j++) cur[j]=j;
    vector<int> other(M,0);
    vector<char> invol(M,0);
    for(int i=0;i<M;i++){
        int p=A[i], q=A[i]+1;
        if(cur[p]==1){ invol[i]=1; other[i]=cur[q]; }
        else if(cur[q]==1){ invol[i]=1; other[i]=cur[p]; }
        swap(cur[p],cur[q]);
    }
    vector<int> fpos(N+1);
    for(int j=1;j<=N;j++) fpos[cur[j]]=j;
    string out;
    out.reserve((size_t)M*6);
    char buf[16];
    for(int i=0;i<M;i++){
        int ans = invol[i] ? fpos[other[i]] : fpos[1];
        int l=snprintf(buf,sizeof(buf),"%d\n",ans);
        out.append(buf,l);
    }
    fputs(out.c_str(),stdout);
    return 0;
}

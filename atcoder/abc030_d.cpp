#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,a; if(scanf("%d %d",&N,&a)!=2) return 0;
    char ks[100005]; if(scanf("%s",ks)!=1) return 0;
    vector<int> b(N+1);
    for(int i=1;i<=N;i++) scanf("%d",&b[i]);
    vector<int> path; vector<int> first(N+1,-1);
    int v=a;
    while(first[v]<0){ first[v]=(int)path.size(); path.push_back(v); v=b[v]; }
    int c=first[v]; int L=(int)path.size()-c;
    string s(ks);
    bool small = s.size()<=18;
    if(small){
        long long kk=0; for(char ch:s) kk=kk*10+(ch-'0');
        if(kk<(long long)path.size()){ printf("%d\n", path[kk]); return 0; }
        long long pos = c + (kk-c)%L;
        printf("%d\n", path[pos]);
        return 0;
    }
    long long r=0; for(char ch:s) r=(r*10+(ch-'0'))%L;
    long long pos = c + ((r-c)%L+L)%L;
    printf("%d\n", path[pos]);
    return 0;
}

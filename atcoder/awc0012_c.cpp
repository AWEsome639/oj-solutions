#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,K,M; if(scanf("%d %d %d",&N,&K,&M)!=3) return 0;
    vector<long long> e,b;
    for(int i=0;i<N;i++){ int h; long long p; scanf("%d %lld",&h,&p); if(h==1) e.push_back(p); else b.push_back(p); }
    int needE=M, needB=K-M;
    if((int)e.size()<needE || (int)b.size()<needB || needE<0 || needB<0){ printf("-1\n"); return 0; }
    sort(e.rbegin(),e.rend()); sort(b.rbegin(),b.rend());
    long long sum=0;
    for(int i=0;i<needE;i++) sum+=e[i];
    for(int i=0;i<needB;i++) sum+=b[i];
    printf("%lld\n",sum);
    return 0;
}

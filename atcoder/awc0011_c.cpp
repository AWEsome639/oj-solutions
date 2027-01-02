#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; unsigned long long K;
    if(scanf("%d %llu",&N,&K)!=2) return 0;
    long long cnt=0; unsigned long long orv=0;
    for(int i=0;i<N;i++){ unsigned long long a; scanf("%llu",&a); if((a|K)==K){ cnt++; orv|=a; } }
    if(cnt>0 && orv==K) printf("%lld\n",cnt); else printf("-1\n");
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,K; if(scanf("%d %d",&N,&K)!=2) return 0;
    int cnt=0;
    for(int i=0;i<N;i++){ int s; scanf("%d",&s); if(s>=K) cnt++; }
    printf("%d\n",cnt);
    return 0;
}

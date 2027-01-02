#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,S,T; if(scanf("%d %d %d",&N,&S,&T)!=3) return 0;
    long long tot=0;
    for(int i=0;i<N;i++){ int a; scanf("%d",&a); tot+=a; }
    printf("%s\n", S*60+tot<=T*60 ? "Yes":"No");
    return 0;
}

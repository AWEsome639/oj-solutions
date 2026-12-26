#include <bits/stdc++.h>
using namespace std;
static int pos[300005];
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    for(int i=1;i<=N;i++){ int x; scanf("%d",&x); pos[x]=i; }
    int k=N;
    while(k>1 && pos[k-1]<pos[k]) k--;
    printf("%d\n", k-1);
    return 0;
}

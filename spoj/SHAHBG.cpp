#include <bits/stdc++.h>
using namespace std;
int main(){
    int Q;
    if(scanf("%d",&Q)!=1) return 0;
    vector<char> occ(20005,0);
    int groups=0;
    for(int i=0;i<Q;i++){
        int p; scanf("%d",&p);
        groups++;
        if(p-1>=0 && occ[p-1]) groups--;
        if(p+1<(int)occ.size() && occ[p+1]) groups--;
        occ[p]=1;
        printf("%d\n",groups);
    }
    printf("Justice\n");
    return 0;
}

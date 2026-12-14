#include <bits/stdc++.h>
using namespace std;
int main(){
    int n,k; scanf("%d%d",&n,&k);
    if(k==1){ printf("Poor E.S.!\n"); return 0; }
    int ans=(n-1 + (k-1) - 1)/(k-1);
    printf("%d\n",ans);
    return 0;
}
// Time: O(1), Memory: O(1)

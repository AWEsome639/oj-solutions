#include <bits/stdc++.h>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int x,y; scanf("%d %d",&x,&y);
        /* P(classified as coder) = x*y + (100-x)*(100-y), in units of 1/10000 */
        int num = x*y + (100-x)*(100-y);
        printf("%.2f%%\n", num/100.0);
    }
    return 0;
}

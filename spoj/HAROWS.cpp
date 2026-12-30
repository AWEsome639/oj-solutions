#include <cstdio>
#include <algorithm>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    for(int tc=1;tc<=T;tc++){
        int n; scanf("%d",&n);
        int rmost[16];
        char line[32];
        for(int i=0;i<n;i++){
            scanf("%s",line);
            int r=0;
            for(int j=0;j<n;j++) if(line[j]=='1') r=j+1;
            rmost[i]=r;
        }
        int swaps=0;
        for(int i=1;i<=n;i++){
            int j=i-1;
            while(j<n && rmost[j]>i) j++;
            if(j==n) { continue; }
            swaps += j-(i-1);
            for(int k=j;k>i-1;k--) rmost[k]=rmost[k-1];
        }
        printf("Case #%d: %d\n",tc,swaps);
    }
    return 0;
}

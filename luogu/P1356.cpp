#include <cstdio>
#include <vector>
#include <cstdlib>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1)return 0;
    while(T--){
        int n,k;
        if(scanf("%d %d",&n,&k)!=2) return 0;
        vector<int> a(n);
        for(int i=0;i<n;i++){ if(scanf("%d",&a[i])!=1) return 0; }
        // dp[j]：当前能否凑出余数 j
        vector<char> dp(k,0), nd(k,0);
        int r0=((a[0]%k)+k)%k;
        dp[r0]=1;
        for(int i=1;i<n;i++){
            fill(nd.begin(), nd.end(), 0);
            int x=((a[i]%k)+k)%k;
            for(int j=0;j<k;j++) if(dp[j]){
                nd[(j+x)%k]=1;
                nd[((j-x)%k+k)%k]=1;
            }
            dp=nd;
        }
        printf("%s\n", dp[0]?"Divisible":"Not divisible");
    }
    return 0;
}

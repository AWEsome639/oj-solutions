#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
const int NEG=-2000000000;
int main(){
    int n;
    while(scanf("%d",&n)==1){
        vector<int> a(n+1);
        for(int i=1;i<=n;i++){ if(scanf("%d",&a[i])!=1) return 0; }
        // dp[j]：前 i 个数已分配、第 i 个数是子序列 A 的末尾、A 有 j 个元素时，B 的末尾最小值
        vector<int> dp(n+2, 2000000000), nd(n+2, 2000000000);
        dp[1]=NEG;   // 第 1 个数进 A，A 长 1，B 为空
        for(int i=1;i<n;i++){
            fill(nd.begin(), nd.end(), 2000000000);
            for(int j=1;j<=i;j++){
                if(dp[j]>1000000000) continue;
                // a[i+1] 进 A：需 a[i] < a[i+1]
                if(a[i]<a[i+1]) nd[j+1]=min(nd[j+1], dp[j]);
                // a[i+1] 进 B：需 dp[j] < a[i+1]；交换角色后 A' 长 = i+1-j
                if(dp[j]<a[i+1]) nd[i+1-j]=min(nd[i+1-j], a[i]);
            }
            dp=nd;
        }
        bool ok=false;
        for(int j=1;j<=n;j++) if(dp[j]<=1000000000 && j==n/2) ok=true;
        printf("%s\n", ok? "Yes!" : "No!");
    }
    return 0;
}

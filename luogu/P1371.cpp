#include <cstdio>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    char buf[300005];
    if(scanf("%s",buf)!=1)return 0;
    string s=buf; n=s.size();
    // 0-based
    // 统计原串 NOI 子序列数、NO 数、OI 数
    ll totalNOI=0, totalNO=0, totalOI=0;
    {
        ll cn=0, cno=0;
        for(char c:s){
            if(c=='N') cn++;
            else if(c=='O') cno+=cn;
            else totalNOI+=cno;
        }
        totalNO=cno;
        ll co=0, coi=0;
        for(char c:s){
            if(c=='O') co++;
            else if(c=='I') coi+=co;
        }
        totalOI=coi;
    }
    ll best=0;
    best=max(best, totalOI);   // 在最前面插 N
    best=max(best, totalNO);   // 在最后面插 I
    // 在第 p 个位置（0..n，插在 s[p] 之前）插 O：
    // gain = (#N 在 p 之前) * (#I 在 p 之后)
    vector<ll> preN(n+2,0), sufI(n+2,0);
    for(int i=0;i<n;i++) preN[i+1]=preN[i]+(s[i]=='N');
    for(int i=n-1;i>=0;i--) sufI[i]=sufI[i+1]+(s[i]=='I');
    for(int p=0;p<=n;p++){
        best=max(best, preN[p]*sufI[p]);
    }
    printf("%lld\n", totalNOI+best);
    return 0;
}

#include <cstdio>
#include <string>
#include <algorithm>
using namespace std;
typedef long long ll;
ll C[30][30];
int main(){
    for(int i=0;i<=27;i++){ C[i][0]=1; for(int j=1;j<=i;j++) C[i][j]=C[i-1][j-1]+(j<=i-1?C[i-1][j]:0); }
    char buf[32];
    if(scanf("%s",buf)!=1)return 0;
    string s=buf;
    int len=s.size();
    // 合法性：严格递增、长度 1..6
    for(int i=0;i<len;i++){
        if(s[i]<'a'||s[i]>'z'){ printf("0\n"); return 0; }
        if(i>0 && s[i]<=s[i-1]){ printf("0\n"); return 0; }
    }
    if(len>6){ printf("0\n"); return 0; }
    ll ans=0;
    // 所有更短长度
    for(int k=1;k<len;k++) ans += C[26][k];
    // 同长度内按字典序：逐位枚举更小的可选字母
    int prev=-1;
    for(int i=0;i<len;i++){
        int cur=s[i]-'a';
        // 该位可以填 prev+1 .. cur-1，剩下 (len-i-1) 位从 (cur 之后剩余字母) 里选
        for(int c=prev+1;c<cur;c++){
            int rest = len-i-1;
            int avail = 26-c-1;   // 排在 c 后面可用的字母数
            if(avail>=rest) ans += C[avail][rest];
        }
        prev=cur;
    }
    ans+=1;   // 自身
    printf("%lld\n", ans);
    return 0;
}

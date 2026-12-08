// P11751 [COCI 2024/2025 #5] 呜哇 / Wow
// 每个字母加密成两行若干列：v 是 4 列，w 是 8 列（正好等于 v 重复两次）；相邻字母之间恰好一列空列（全是 '.'）。
// 从左往右扫：看第 p+4 列是否为空列——空 ⇒ 当前字母是 v(4列) 且那列就是分隔列；非空 ⇒ 是 w(8列)。
#include <cstdio>
#include <cstring>
#include <string>
using namespace std;
int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    static char r0[2005], r1[2005];
    if(scanf("%s",r0)!=1) return 0;
    if(scanf("%s",r1)!=1) return 0;
    string ans;
    int p=0;
    while(p<n){
        bool w = false;
        if(p+4 < n && (r0[p+4] != '.' || r1[p+4] != '.')) w = true;
        ans += (w? 'w' : 'v');
        p += (w? 8 : 4);
        if(p<n) p += 1;     // 分隔空列
    }
    printf("%s\n", ans.c_str());
    return 0;
}

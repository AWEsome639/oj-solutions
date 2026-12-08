#include <cstdio>
#include <vector>
using namespace std;
typedef unsigned long long ull;
int main(){
    int n; ull k;
    if(scanf("%d %llu",&n,&k)!=2)return 0;
    // 1-based：第 1 个是空集；之后字典序
    // 逐位 i：以 i 开头的子集块大小 = 2^(n-i)
    if(k==1){ printf("0\n"); return 0; }
    k--;   // 0-based，从第一个非空子集开始
    vector<int> ans;
    for(int i=1;i<=n;i++){
        // 含 i 的块大小 = 2^(n-i)
        ull block = 1ULL << (n-i);
        if(k < block){ ans.push_back(i); }   // 选 i
        else k -= block;                      // 跳过含 i 的整块
    }
    for(size_t i=0;i<ans.size();i++) printf("%d%c", ans[i], i+1==ans.size()?'\n':' ');
    return 0;
}

#include <cstdio>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    char buf[64];
    if(scanf("%s",buf)!=1)return 0;   // '+'
    vector<string> letters(n-1);
    for(int i=0;i<n-1;i++){ if(scanf("%s",buf)!=1) return 0; letters[i]=buf; }
    // 读表格 (n-1) 行，每行：行首字母 + (n-1) 个结果
    vector<vector<string>> tab(n-1, vector<string>(n-1));
    vector<string> rowHead(n-1);
    for(int i=0;i<n-1;i++){
        if(scanf("%s",buf)!=1) return 0;
        rowHead[i]=buf;
        for(int j=0;j<n-1;j++){ if(scanf("%s",buf)!=1) return 0; tab[i][j]=buf; }
    }
    int base=n-1;
    // 暴力枚举 0..base-1 的排列（base<=9）
    vector<int> perm(base);
    for(int i=0;i<base;i++) perm[i]=i;
    do{
        map<string,int> val;
        for(int i=0;i<base;i++) val[letters[i]]=perm[i];
        bool ok=true;
        for(int i=0;i<base&&ok;i++)for(int j=0;j<base&&ok;j++){
            int a=val[rowHead[i]], b=val[letters[j]];
            int sum=a+b, hi=sum/base, lo=sum%base;
            string expect;
            if(hi>0){
                // 首位数字 hi 对应的字母 + 末位 lo 对应的字母
                string h,l;
                for(auto&kv:val){ if(kv.second==hi)h=kv.first; if(kv.second==lo)l=kv.first; }
                if(h.empty()||l.empty()){ ok=false; break; }
                expect=h+l;
            } else {
                for(auto&kv:val) if(kv.second==lo) expect=kv.first;
                if(expect.empty()){ ok=false; break; }
            }
            if(expect!=tab[i][j]){ ok=false; break; }
        }
        if(ok){
            for(int i=0;i<base;i++) printf("%s=%d ", letters[i].c_str(), perm[i]);
            printf("\n%d\n", base);
            return 0;
        }
    }while(next_permutation(perm.begin(), perm.end()));
    return 0;
}

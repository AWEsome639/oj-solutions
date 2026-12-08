// P7398 [COCI 2020/2021 #5] Šifra
// 字符串只含小写字母与数字，字母是分隔符；把每段连续数字当作一个数（最多 3 位），
// 统计有多少个不同的数。
#include <cstdio>
#include <set>
using namespace std;
int main(){
    static char s[128];
    if(scanf("%s",s)!=1) return 0;
    set<int> seen;
    int i=0;
    while(s[i]){
        if(s[i]>='0' && s[i]<='9'){
            int v=0;
            while(s[i]>='0' && s[i]<='9'){ v=v*10+(s[i]-'0'); i++; }
            seen.insert(v);
        } else i++;
    }
    printf("%d\n", (int)seen.size());
    return 0;
}

#include <cstdio>
#include <vector>
#include <string>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
int main(){
    ull x,y;
    if(scanf("%llu %llu",&x,&y)!=2)return 0;
    vector<string> ops;
    if(x==1 || y==1){
        // 已有一个变量直接等于 x*y
        printf("0\n");
        return 0;
    }
    // k = 较小者做二进制分解，M = 较大者
    ull k = (x<y? x : y);
    ull M = (x<y? y : x);
    // P：存放 M 的变量名；C：累加器（初值 0）
    char P = (M==x)? 'A' : 'B';
    char C = 'C';
    // 从最低位开始
    bool started=false;
    for(int i=0;i<63;i++){
        if(k>>i & 1ULL){
            // 累加 C = C + P
            string s; s += C; s += ' '; s += P; s += ' '; s += C;
            ops.push_back(s);
        }
        if((k >> (i+1)) == 0ULL) break;
        // 还有更高位，需要把 P 翻倍
        string s; s += P; s += ' '; s += P; s += ' '; s += P;
        ops.push_back(s);
    }
    printf("%d\n", (int)ops.size());
    for(auto&o:ops) printf("%s\n", o.c_str());
    return 0;
}

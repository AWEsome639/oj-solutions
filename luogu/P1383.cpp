#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    // seq[t] = 第 t 次修改后字符串长度；T 会在 s 的对应位置写入（后续撤销后重写覆盖即可）
    vector<int> seq;
    seq.push_back(0);
    vector<char> s(n+5);
    for(int i=0;i<n;i++){
        char op[4]; if(scanf("%s",op)!=1) return 0;
        if(op[0]=='T'){
            char x[4]; if(scanf("%s",x)!=1) return 0;
            int len=seq.back()+1;
            s[len-1]=x[0];
            seq.push_back(len);
        } else if(op[0]=='U'){
            int x; if(scanf("%d",&x)!=1) return 0;
            int t=(int)seq.size()-1;
            seq.push_back(seq[t-x]);
        } else {
            int x; if(scanf("%d",&x)!=1) return 0;
            putchar(s[x-1]); putchar('\n');
        }
    }
    return 0;
}

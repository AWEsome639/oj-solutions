#include <cstdio>
#include <string>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    char buf[300005];
    if(scanf("%s",buf)!=1)return 0;
    string s=buf;
    double e1=0, e2=0, score=0;   // E[len], E[len^2]
    for(char c:s){
        if(c=='o'){
            score += 2*e1+1;
            e2 = e2 + 2*e1 + 1;
            e1 = e1 + 1;
        } else if(c=='x'){
            e1=0; e2=0;
        } else {
            // 50% 变成 o
            score += (2*e1+1)*0.5;
            e2 = (e2 + 2*e1 + 1)*0.5;   // 失败时 len=0，贡献为 0
            e1 = (e1+1)*0.5;
        }
    }
    printf("%.4f\n", score);
    return 0;
}

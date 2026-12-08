#include <cstdio>
#include <string>
#include <algorithm>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    char buf[400];
    if(scanf("%s",buf)!=1)return 0;
    string s=buf;
    int best=0;
    for(int cut=0;cut<n;cut++){
        // 从 cut 向右收集
        int cnt=0;
        char col=0;
        for(int i=0;i<n;i++){
            char c=s[(cut+i)%n];
            if(c=='w'){ cnt++; continue; }
            if(col==0){ col=c; cnt++; continue; }
            if(c==col){ cnt++; } else break;
        }
        int left=cnt;
        // 从 cut-1 向左收集
        cnt=0; col=0;
        for(int i=1;i<=n;i++){
            char c=s[((cut-i)%n+n)%n];
            if(c=='w'){ cnt++; continue; }
            if(col==0){ col=c; cnt++; continue; }
            if(c==col){ cnt++; } else break;
        }
        int right=cnt;
        best=max(best, min(left+right, n));
    }
    printf("%d\n", best);
    return 0;
}

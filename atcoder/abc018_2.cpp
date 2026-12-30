#include <cstdio>
#include <algorithm>
using namespace std;
int main(){
    char s[105]; if(scanf("%s",s)!=1) return 0;
    int n=0; while(s[n]) n++;
    int m; scanf("%d",&m);
    for(int i=0;i<m;i++){
        int l,r; scanf("%d %d",&l,&r);
        reverse(s+l-1, s+r);
    }
    printf("%s\n", s);
    return 0;
}

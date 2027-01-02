#include <bits/stdc++.h>
using namespace std;
int main(){
    int H,W,K; if(scanf("%d %d %d",&H,&W,&K)!=3) return 0;
    char c1[4],c2[4]; scanf("%3s %3s",c1,c2);
    for(int i=0;i<H;i++){
        char s[128]; scanf("%s",s);
        for(int r=0;r<K;r++){
            for(int j=0;j<W;j++){
                char c = s[j]=='#'?c1[0]:c2[0];
                for(int t=0;t<K;t++) putchar(c);
            }
            putchar('\n');
        }
    }
    return 0;
}

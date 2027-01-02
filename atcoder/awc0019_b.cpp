#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,K; if(scanf("%d %d",&N,&K)!=2) return 0;
    int cnt=0;
    char buf[2048];
    for(int i=0;i<N;i++){ scanf("%2047s",buf); int c=0; for(char *p=buf;*p;p++) if(*p=='!') c++; if(c>=K) cnt++; }
    printf("%d\n",cnt);
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
int main(){
    char buf[100005];
    if(scanf("%s",buf)!=1) return 0;
    int n=(int)strlen(buf);
    int c=(n-1)/2;
    int L=c, R=c;
    while(L>0 && buf[L-1]==buf[L]) L--;
    while(R<n-1 && buf[R+1]==buf[R]) R++;
    int a=n-L, b=R+1;
    int best=min(a,b);
    int half=n/2;
    if(half>best) best=half;
    printf("%d\n",best);
    return 0;
}

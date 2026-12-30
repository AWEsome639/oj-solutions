#include <cstdio>
int main(){
    int n; char s[105];
    if(scanf("%d %s",&n,s)!=2) return 0;
    int sum=0;
    for(int i=0;i<n;i++){
        char c=s[i];
        if(c=='A') sum+=4; else if(c=='B') sum+=3; else if(c=='C') sum+=2; else if(c=='D') sum+=1;
    }
    printf("%.12f\n", (double)sum/n);
    return 0;
}

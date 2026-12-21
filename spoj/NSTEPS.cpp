#include <bits/stdc++.h>
using namespace std;
int main(){int n;scanf("%d",&n);while(n--){int x,y;scanf("%d %d",&x,&y);if(x==y||x==y+2)printf("%d\n",(x%2==0)?x+y:x+y-1);else printf("No Number\n");}return 0;}

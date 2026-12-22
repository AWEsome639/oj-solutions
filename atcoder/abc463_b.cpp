#include <bits/stdc++.h>
using namespace std;
int main(){int N;char X;if(scanf("%d %c",&N,&X)!=2)return 0;int col=X-'A';bool ok=false;char buf[16];for(int i=0;i<N;i++){scanf("%s",buf);if(buf[col]=='o')ok=true;}puts(ok?"Yes":"No");return 0;}

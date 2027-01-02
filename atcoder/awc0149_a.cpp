#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int h,w,R,C;scanf("%d %d",&h,&w);scanf("%d %d",&R,&C);
vector<string> st(R);for(int i=0;i<R;i++){char buf[128];scanf("%s",buf);st[i]=buf;}
vector<string> g(h,string(w,'.'));
int n;scanf("%d",&n);
for(int j=0;j<n;j++){int r,c;scanf("%d %d",&r,&c);
for(int a=0;a<R;a++){int rr=r+a-1;if(rr<0||rr>=h)continue;
for(int b=0;b<C;b++){if(st[a][b]!='#')continue;int cc=c+b-1;if(cc<0||cc>=w)continue;g[rr][cc]='#';}}}
for(int i=0;i<h;i++)printf("%s\n",g[i].c_str());return 0;}

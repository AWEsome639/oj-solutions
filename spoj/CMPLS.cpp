#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int T;if(scanf("%d",&T)!=1)return 0;string out;while(T--){int s,c;scanf("%d %d",&s,&c);vector<vector<ll>> rows;rows.push_back(vector<ll>(s));for(int i=0;i<s;i++)scanf("%lld",&rows[0][i]);
 while(rows.back().size()>1){auto &prev=rows.back();vector<ll> nxt(prev.size()-1);for(size_t i=0;i+1<prev.size();i++)nxt[i]=prev[i+1]-prev[i];rows.push_back(move(nxt));}
 for(int k=0;k<c;k++){for(int r=(int)rows.size()-1;r>=0;r--){ll add=(r+1<(int)rows.size())?rows[r+1].back():0;rows[r].push_back(rows[r].back()+add);}}
 char buf[32];for(int i=0;i<c;i++){if(i)out+=' ';int l=sprintf(buf,"%lld",rows[0][s+i]);out.append(buf,l);}out+='\n';}
 fwrite(out.data(),1,out.size(),stdout);return 0;}

#include <bits/stdc++.h>
using namespace std;
static int gd(int a,int b){while(b){int t=a%b;a=b;b=t;}return a;}
int main(){int T;if(scanf("%d",&T)!=1)return 0;vector<int> qs(T);int maxN=0;for(int i=0;i<T;i++){scanf("%d",&qs[i]);if(qs[i]>maxN)maxN=qs[i];}
 const int INF=maxN+1;vector<int> minZ(maxN+1,INF);vector<int> trig(maxN+1,0);
 for(int m=2;m*m+1<=maxN;m++){for(int n=1;n<m;n++){if(((m-n)&1)==0)continue;if(gd(m,n)!=1)continue;int c=m*m+n*n;if(c>maxN)break;int a=m*m-n*n,b=2*m*n;trig[c]++;for(int ka=a,kb=b,kc=c;kc<=maxN;ka+=a,kb+=b,kc+=c){if(kc<minZ[ka])minZ[ka]=kc;if(kc<minZ[kb])minZ[kb]=kc;if(kc<minZ[kc])minZ[kc]=kc;}}}
 vector<int> freq(maxN+2,0);for(int p=1;p<=maxN;p++){if(minZ[p]<=maxN)freq[minZ[p]]++;}
 vector<int> tri_pref(maxN+1,0),used_pref(maxN+1,0);int tc=0,uc=0;for(int i=1;i<=maxN;i++){tc+=trig[i];uc+=freq[i];tri_pref[i]=tc;used_pref[i]=uc;}
 string out;out.reserve((size_t)T*16);char buf[32];for(int q:qs){int l=sprintf(buf,"%d %d\n",tri_pref[q],q-used_pref[q]);out.append(buf,l);}fwrite(out.data(),1,out.size(),stdout);return 0;}

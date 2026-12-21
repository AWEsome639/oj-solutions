#include <bits/stdc++.h>
using namespace std;
string addB(const string&a,const string&b){ string r; int i=a.size()-1,j=b.size()-1,c=0; while(i>=0||j>=0||c){ int s=c+(i>=0?a[i]-'0':0)+(j>=0?b[j]-'0':0); r+=char('0'+s%10); c=s/10; i--;j--; } reverse(r.begin(),r.end()); return r; }
string subB(const string&a,const string&b){ string r; int i=a.size()-1,j=b.size()-1,br=0; while(i>=0){ int s=(a[i]-'0')-br-(j>=0?b[j]-'0':0); if(s<0){s+=10;br=1;}else br=0; r+=char('0'+s); i--;j--; } while(r.size()>1 && r.back()=='0') r.pop_back(); reverse(r.begin(),r.end()); return r; }
string div2(const string&a){ string r; int rem=0; for(char ch:a){ int cur=rem*10+(ch-'0'); r+=char('0'+cur/2); rem=cur%2; } size_t p=r.find_first_not_of('0'); if(p==string::npos) return "0"; return r.substr(p); }
int main(){ string s,d; for(int t=0;t<10;t++){ if(!(cin>>s)) break; cin>>d; cout<<div2(addB(s,d))<<"\n"<<div2(subB(s,d))<<"\n"; } return 0; }

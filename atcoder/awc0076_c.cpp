#include <bits/stdc++.h>
using namespace std;

long long evalExpr(const vector<string>& t, const vector<char>& px, bool flip){
  vector<long long> st;
  int n=t.size();
  for(int i=n-1;i>=0;i--){
    string s=t[i];
    if(s.size()==1 && (s[0]=='+'||s[0]=='-'||s[0]=='*'||s[0]=='/')){
      char op=s[0];
      if(flip && px[i]){
        if(op=='+') op='-';
        else if(op=='-') op='+';
        else if(op=='*') op='/';
        else op='*';
      }
      long long a=st.back(); st.pop_back();
      long long b=st.back(); st.pop_back();
      long long r=0;
      if(op=='+') r=a+b;
      else if(op=='-') r=a-b;
      else if(op=='*') r=a*b;
      else r=a/b;
      st.push_back(r);
    } else {
      st.push_back(stoll(s));
    }
  }
  return st.empty()?0:st.back();
}

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N; if(!(cin>>N)) return 0;
vector<string> t(N);
for(int i=0;i<N;i++) cin>>t[i];
int K; cin>>K;
vector<char> px(N,0);
for(int i=0;i<K;i++){ int p; cin>>p; px[p-1]=1; }
cout<<evalExpr(t,px,false)<<'\n';
cout<<evalExpr(t,px,true)<<'\n';
return 0;}

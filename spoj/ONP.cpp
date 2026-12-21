#include <bits/stdc++.h>
using namespace std;
int main(){int t;scanf("%d",&t);while(t--){char s[500];scanf("%s",s);stack<char> st;for(int i=0;s[i];i++){char c=s[i];if(c>='a'&&c<='z')putchar(c);else if(c=='('){}else if(c==')'){putchar(st.top());st.pop();}else st.push(c);}putchar('\n');}return 0;}

#include <bits/stdc++.h>
using namespace std;
char S[500005];
vector<vector<int>> lists;
int main(){scanf("%s",S);int n=strlen(S);
 lists.push_back({});
 vector<int> st;st.push_back(0);
 for(int i=0;i<n;i++){
   char c=S[i];
   if(c=='('){int g=lists.size();lists.push_back({});lists[st.back()].push_back(-(g+1));st.push_back(g);}
   else if(c==')'){st.pop_back();}
   else lists[st.back()].push_back(i);
 }
 struct Fr{int l;bool rev;bool flip;size_t i;};
 vector<Fr> fs;fs.push_back({0,false,false,0});
 string out;out.reserve(n);
 while(!fs.empty()){
   Fr&f=fs.back();
   if(f.i>=lists[f.l].size()){fs.pop_back();continue;}
   size_t pos=f.rev?lists[f.l].size()-1-f.i:f.i;f.i++;
   int it=lists[f.l][pos];
   if(it>=0){char c=S[it];if(f.flip){c=isupper(c)?tolower(c):toupper(c);}out.push_back(c);}
   else{int g=-it-1;fs.push_back({g,!f.rev,!f.flip,0});}
   if(fs.size()>400000){/*guard*/}
 }
 printf("%s\n",out.c_str());return 0;}

#include <bits/stdc++.h>
using namespace std;
int main(){
 freopen("string.in","r",stdin); freopen("string.out","w",stdout);
 static char s[100005]; if(scanf("%100000s",s)!=1) return 0;
 int id[26]; fill(id,id+26,-1); int k=0; for(char *p=s;*p;p++) if(id[*p-'a']==-1) id[*p-'a']=k++;
 int c[26][26]={}, same=0; for(int i=1;s[i];i++){int x=id[s[i-1]-'a'],y=id[s[i]-'a']; if(x==y) same++; else c[x][y]++;}
 int lo=k/2, hi=k-lo, L=1<<lo, H=1<<hi;
 vector<vector<int>> sl(k,vector<int>(L)), sh(k,vector<int>(H));
 for(int x=0;x<k;x++){
   for(int m=1;m<L;m++){int b=__builtin_ctz((unsigned)m); sl[x][m]=sl[x][m&(m-1)]+c[x][b];}
   for(int m=1;m<H;m++){int b=__builtin_ctz((unsigned)m); sh[x][m]=sh[x][m&(m-1)]+c[x][lo+b];}
 }
 int size=1<<k; vector<int> dp(size,INT_MAX/2); dp[0]=0;
 for(int mask=1;mask<size;mask++) for(int t=mask;t;t&=t-1){int x=__builtin_ctz((unsigned)t), prev=mask^(1<<x); dp[mask]=min(dp[mask],dp[prev]+sl[x][prev&(L-1)]+sh[x][prev>>lo]);}
 printf("%d\n",1+same+dp[size-1]);
}

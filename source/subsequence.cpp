#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007;
struct FastInput { static const int S=1<<16; char b[S]; int p=0,n=0; char get(){if(p==n){n=fread(b,1,S,stdin);p=0;if(!n)return 0;}return b[p++];} int read(){char c; do c=get(); while(c && c<'0'); int x=0; while(c>='0'&&c<='9'){x=x*10+c-'0';c=get();}return x;}} in;
int main(){
 freopen("subsequence.in","r",stdin); freopen("subsequence.out","w",stdout);
 int n=in.read(); vector<int> a(n),sorted; for(int &x:a)x=in.read(); sorted=a; sort(sorted.begin(),sorted.end()); sorted.erase(unique(sorted.begin(),sorted.end()),sorted.end());
 vector<int> last(sorted.size()),bc(n+1); vector<long long> bs(n+1); long long totalPos=0, cnt=0, squares=0,ans=0;
 auto add=[&](int p,int v){for(int j=p;j<=n;j+=j&-j){bc[j]+=v;bs[j]+=1LL*p*v;}};
 for(int i=1;i<=n;i++){
  int id=lower_bound(sorted.begin(),sorted.end(),a[i-1])-sorted.begin(), p=last[id];
  long long pc=0,ps=0; for(int j=p;j;j-=j&-j){pc+=bc[j];ps+=bs[j];}
  long long sum=totalPos-ps-1LL*p*(cnt-pc);
  squares=(squares+2*(sum%MOD)+i-p)%MOD; ans=(ans+squares)%MOD;
  if(p){add(p,-1);totalPos-=p;cnt--;}
  add(i,1);totalPos+=i;cnt++;last[id]=i;
 }
 printf("%lld\n",ans);
}

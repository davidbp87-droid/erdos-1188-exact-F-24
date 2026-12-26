// Exact F(X) for X<=24: DLX enumeration of minimal distinct covering
// systems, restricted to moduli all of whose prime factors p satisfy
// p^2<=X. Restriction is Martins' smoothness lemma (see README):
// in a minimal distinct covering system every modulus is sqrt(X)-smooth
// when all moduli are <=X. Period = lcm of eligible moduli.
#include <bits/stdc++.h>
using namespace std;
int X,L,W; vector<int> mods;
vector<vector<unsigned long long>> masks;
bool usedMod[256]; bool forb[256][256];
vector<pair<int,int>> chosen;
long long total=0,nodes=0; int maxk=0;
void rec(double dens, unsigned long long* covered, unsigned long long* ones, int uncovered){
 nodes++;
 if(uncovered==0){
   for(auto [n,r]:chosen){ auto &m=masks[n*256+r]; bool priv=false;
     for(int w=0;w<W;w++) if(m[w]&ones[w]){priv=true;break;}
     if(!priv) return; }
   total++; maxk=max(maxk,(int)chosen.size());
   if(X==24){ cerr<<"SYS"; for(auto [n,r]:chosen) cerr<<" "<<r<<"mod"<<n; cerr<<"\n"; }
   return;
 }
 double rem=0; long long cap=0;
 for(int n:mods) if(!usedMod[n]){rem+=1.0/n; cap+=L/n;}
 if(dens+rem<1-1e-12 || uncovered>cap) return;
 for(auto [n,r]:chosen){ auto &m=masks[n*256+r]; bool priv=false;
   for(int w=0;w<W;w++) if(m[w]&ones[w]){priv=true;break;}
   if(!priv) return; }
 int t=-1;
 for(int w=0;w<W;w++){ unsigned long long inv=~covered[w]; if(w==W-1 && L%64) inv&=((1ULL<<(L%64))-1); if(inv){t=w*64+__builtin_ctzll(inv);break;} }
 vector<pair<int,int>> options;
 for(int n:mods) if(!usedMod[n] && !forb[n][t%n]) options.push_back({n,t%n});
 vector<unsigned long long> nc(W),no(W);
 for(size_t i=0;i<options.size();i++){
   auto [n,r]=options[i];
   for(size_t j=0;j<i;j++) forb[options[j].first][options[j].second]=true;
   usedMod[n]=true; auto &m=masks[n*256+r]; int newly=0;
   for(int w=0;w<W;w++){ newly+=__builtin_popcountll(m[w]&~covered[w]);
     no[w]=(ones[w]&~m[w])|(m[w]&~covered[w]); nc[w]=covered[w]|m[w]; }
   chosen.push_back({n,r});
   rec(dens+1.0/n,nc.data(),no.data(),uncovered-newly);
   chosen.pop_back(); usedMod[n]=false;
   for(size_t j=0;j<i;j++) forb[options[j].first][options[j].second]=false;
 }
}
bool eligible(int n,int X){
 for(int p=2;p<=n;p++) if(n%p==0){ bool prime=true; for(int d=2;d*d<=p;d++) if(p%d==0) prime=false;
   if(prime && p*p>X) return false; }
 return true;
}
int main(int argc,char**argv){
 X=atoi(argv[1]);
 for(int n=2;n<=X;n++) if(eligible(n,X)) mods.push_back(n);
 L=1; for(int n:mods) L=lcm(L,n); W=(L+63)/64;
 masks.assign(256*256,{});
 for(int n:mods) for(int r=0;r<n;r++){ masks[n*256+r].assign(W,0); for(int t=r;t<L;t+=n) masks[n*256+r][t/64]|=1ULL<<(t%64); }
 vector<unsigned long long> covered(W,0),ones(W,0);
 auto t0=chrono::steady_clock::now(); rec(0,covered.data(),ones.data(),L); auto t1=chrono::steady_clock::now();
 cout<<"X="<<X<<" mods="; for(int n:mods)cout<<n<<","; cout<<" L="<<L<<" F="<<total<<" maxk="<<maxk<<" nodes="<<nodes<<" sec="<<chrono::duration<double>(t1-t0).count()<<"\n";
}

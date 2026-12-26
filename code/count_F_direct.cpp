// Direct DLX enumeration with NO smoothness restriction (all moduli
// 2..X, period lcm(2..X)). Used to validate the smooth enumeration
// for X<=12 independently of Martins' lemma.
#include <bits/stdc++.h>
using namespace std;
int X,L,W;
vector<vector<unsigned long long>> masks; // index n*64+r
bool usedMod[64]; bool forb[64][64];
vector<pair<int,int>> chosen;
long long total=0,nodes=0;
vector<vector<pair<int,int>>> examples;
void rec(double dens, unsigned long long* covered, unsigned long long* ones, int uncovered){
 nodes++;
 if(uncovered==0){
   for(auto [n,r]:chosen){
     auto &m=masks[n*64+r]; bool priv=false;
     for(int w=0;w<W;w++) if(m[w]&ones[w]){priv=true;break;}
     if(!priv) return;
   }
   total++;
   if(examples.size()<5) examples.push_back(chosen);
   return;
 }
 double rem=0; long long cap=0;
 for(int n=2;n<=X;n++) if(!usedMod[n]){rem+=1.0/n; cap+=L/n;}
 if(dens+rem<1-1e-12 || uncovered>cap) return;
 for(auto [n,r]:chosen){
   auto &m=masks[n*64+r]; bool priv=false;
   for(int w=0;w<W;w++) if(m[w]&ones[w]){priv=true;break;}
   if(!priv) return;
 }
 int t=-1;
 for(int w=0;w<W;w++){ unsigned long long inv=~covered[w]; if(w==W-1 && L%64) inv&=((1ULL<<(L%64))-1); if(inv){t=w*64+__builtin_ctzll(inv);break;} }
 vector<pair<int,int>> options;
 for(int n=2;n<=X;n++) if(!usedMod[n] && !forb[n][t%n]) options.push_back({n,t%n});
 vector<unsigned long long> nc(W), no(W);
 for(size_t i=0;i<options.size();i++){
   auto [n,r]=options[i];
   for(size_t j=0;j<i;j++) forb[options[j].first][options[j].second]=true;
   usedMod[n]=true;
   auto &m=masks[n*64+r]; int newly=0;
   for(int w=0;w<W;w++){
     newly+=__builtin_popcountll(m[w]&~covered[w]);
     no[w]=(ones[w]&~m[w])|(m[w]&~covered[w]);
     nc[w]=covered[w]|m[w];
   }
   chosen.push_back({n,r});
   rec(dens+1.0/n,nc.data(),no.data(),uncovered-newly);
   chosen.pop_back(); usedMod[n]=false;
   for(size_t j=0;j<i;j++) forb[options[j].first][options[j].second]=false;
 }
}
int main(int argc,char**argv){
 X=atoi(argv[1]); L=1; for(int i=2;i<=X;i++) L=lcm(L,i); W=(L+63)/64;
 masks.assign(64*64,{});
 for(int n=2;n<=X;n++) for(int r=0;r<n;r++){ masks[n*64+r].assign(W,0); for(int t=r;t<L;t+=n) masks[n*64+r][t/64]|=1ULL<<(t%64); }
 vector<unsigned long long> covered(W,0), ones(W,0);
 auto t0=chrono::steady_clock::now(); rec(0,covered.data(),ones.data(),L); auto t1=chrono::steady_clock::now();
 cout<<"X="<<X<<" L="<<L<<" F="<<total<<" nodes="<<nodes<<" sec="<<chrono::duration<double>(t1-t0).count()<<"\n";
 for(auto &e:examples){ for(auto &p:e) cout<<p.second<<" mod "<<p.first<<"; "; cout<<"\n"; }
}

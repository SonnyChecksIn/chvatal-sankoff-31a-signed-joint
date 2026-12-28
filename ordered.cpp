// Exact comparisons with the proposed effective prices.
// Signed 128-bit integer inequalities. Tests both orientations in absolute coordinates.
#include <bits/stdc++.h>

using namespace std;
using Z=__int128_t;
using U=uint32_t;
using L=uint64_t;
void require_ok(bool b){if(!b)throw runtime_error("price audit failure");}
int w,B,mask,flip,nh;
vector<L> keys;
vector<array<int64_t,4>> P;
vector<U> base;
vector<L> bits;
constexpr long D=1000000000000000000L;
vector<Z> z;
int head(int a){return a>>1&1;}
int relative(int m,int alpha){return alpha?((m&1)<<1)+(m>>1):m;}
U pack(int a,int b){
 if(head(a)){a^=flip;b^=flip;}
 return U(a)<<B|b;
}
U lookup(int a,int b){
 U key=pack(a,b),slot=key>>6;
 L one=1ULL<<(key&63);
 require_ok(bits[slot]&one);
 U idx=base[slot]+__builtin_popcountll(bits[slot]&(one-1));
 require_ok(keys[idx]==key);return idx;
}
int hist(int a){
 int h=0;for(int i=1;i<w;i++)h|=(((a>>(2*i+1))&1)^head(a))<<(i-1);
 return h;
}
struct Direction{
 int id;
 Z R[4][4];
 void build(int a,int b){
  id=hist(a);
  for(auto& row:R)for(auto& x:row)x=0;
  const int old=a>>(B-2);
  for(int u=0;u<2;u++)for(int c=0;c<2;c++){
   int r=c,nb=0;
   for(int j=w-1;j>=0;j--){
    int d=b>>(2*j)&3;
    int y=max({d&1,r,int((d>>1)==u)});
    nb=4*nb+(d&2)+y-r;r=y-(d&1);
   }
   int na=((4*a)&mask)+2*u+r;
   U next=lookup(na,nb);
   Z coeff=z[4*id+2*(u!=head(a))+r];
   for(int m=0;m<4;m++){
    int response=(old&1)?0:m|(1<<(old>>1));
    long value=P[next][relative(response,u)];
    Z cost=(coeff+(value>0))*value;
    for(int n=0;n<4;n++)if(((n>>u)&1)==c)R[m][n]+=cost;
   }
  }
 }
};
int main(int argc,char**argv){
 try{
  require_ok(argc==4&&sizeof(long)==8);
  w=stoi(argv[1]);require_ok(w>=1&&w<=8);
  B=2*w;mask=(1<<B)-1;flip=mask&0xaaaa;nh=1<<(w-1);
  require_ok(w==8);
  z.resize(4*nh);
  for(auto& p:z){
   long t;require_ok(bool(cin>>t)&&t>0&&t<D);p=t;
  }
  ifstream f(argv[2],ios::binary|ios::ate);
  require_ok(f.tellg()>0&&f.tellg()%8==0&&f.tellg()<=8LL*66394558);
  size_t n=f.tellg()/8;f.seekg(0);
  keys.resize(n);require_ok(bool(f.read((char*)keys.data(),8*n)));
  P.resize(n);
  ifstream g(argv[3],ios::binary);
  require_ok(bool(g.read((char*)P.data(),32*n))&&g.peek()==EOF);
  size_t len=((1ULL<<(2*B))+63)/64;
  base.resize(len);bits.resize(len);
  for(size_t i=0;i<n;i++){
   for(long h:P[i])require_ok(h>-(1L<<58)&&h<(1L<<58));
   L t=keys[i];require_ok(t<(1ULL<<(2*B))&&(!i||t>keys[i-1])&&!head(int(t>>B)));
   bits[t>>6]|=1ULL<<(t&63);
  }
  U pos=0;
  for(size_t i=0;i<len;i++){base[i]=pos;pos+=__builtin_popcountll(bits[i]);}
  lookup(mask/3,mask/3);
  const Z den=D;
  uint64_t tests=0,zeros=0,bad=0;
  #pragma omp parallel reduction(+:tests,zeros,bad)
  {
  Direction x,y;
  #pragma omp for schedule(dynamic,16384)
  for(U i=0;i<n;i++){
   int a=keys[i]>>B,b=keys[i]&mask;
   U j=lookup(b,a);
   x.build(a,b);y.build(b,a);
   Z common=den;
   for(int m=0;m<4;m++)for(int r=0;r<4;r++){
    long H=long(P[i][m])+long(P[j][relative(r,head(b))]);
    require_ok(H>=1);
    Z s=x.R[m][r],t=y.R[r][m];
    Z slack=common*H-s-t;
    bad+=slack<0;tests++;
    if(slack==0)zeros++;
   }
  }
  }
  require_ok(!bad);
  require_ok(tests==1062312928&&zeros==0);
  cout<<"PASS outward absolute tests "<<tests<<" tight "<<zeros<<"\n";
 }catch(exception& e){cerr<<e.what()<<"\n";return 1;}
}

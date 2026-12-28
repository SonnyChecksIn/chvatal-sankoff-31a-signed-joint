// Direct verifier for integer residual sweeps. Little-endian input.
#include <bits/stdc++.h>
using namespace std;
using I=__int128_t; using U=uint32_t; using L=uint64_t;
const U N=66394558, M=65535;
const I S=I(10000000000000000LL);
void need(bool x){if(!x){cerr<<"failure\n";exit(1);}}
I number(){
 string s;need(bool(cin>>s)&&s.size()<=28);
 I n=0;for(auto c:s){need(c>='0'&&c<='9');n=10*n+c-'0';}
 need(n>0&&n<S);return n;
}
template<typename T> vector<T> readfile(const char* name){
 vector<T> t(N);ifstream f(name,ios::binary);
 need(bool(f.read((char*)t.data(),N*sizeof(T)))&&f.peek()==EOF);return t;
}
struct Scan {U arm,delta;};
Scan line[65536][2][2];
int head(int a){return (a>>1)&1;}
unsigned history[65536];
U opposite(U m){return (m>>1)+2*(m&1);}
struct Pair{ L mask; U rank; } __attribute__((packed));
vector<Pair> address(1<<26);
vector<L> keys;
vector<array<long,4>> P;
I coeff[256][2];
U findrow(U a,U b){
 U key=(a<<16)+b;
 if(a&2)key^=0xaaaaaaaaU;
 Pair z=address[key>>6]; L bit=1ULL<<(key%64);
 U i=z.rank+__builtin_popcountll((bit-1)&z.mask);
 need(i<N&&keys[i]==key);
 return i;
}
struct Side{
 I part[2][2][4];
 void init(U a,U b){
  // All masks are relative to the newest bit of their own arm.
  int h=head(a);
  for(int t=0;t<2;t++)for(int c=0;c<2;c++){
   int u=h^t;
   auto [next,d]=line[b][u][c];
   U i=findrow((4*a+2*u+d)&M,next);
   int ca=2*history[a]+t;
   for(U m=0;m<4;m++){
    U s=0;
    for(int r=0;r<2;r++){
     int v=u^r;
     int change=max({int(a>>14&1),int((m>>(h^v))&1),int((a>>15)==unsigned(v))})-int(a>>14&1);
     s+=change<<r;
    }
    long p=P[i][s];
    part[t][c][m]=(coeff[ca][d]+(p>0))*p;
   }
  }
 }
 I eval(U m,U n,int diff)const{
  return part[0][(n>>diff)&1][m]+part[1][(n>>(1-diff))&1][m];
 }
};
int main(int argc,char**argv){
 need(argc==5&&sizeof(P[0])==32);
 for(auto& a:coeff)for(auto& v:a)v=number();
 keys=readfile<L>(argv[1]);{
 auto initial=readfile<array<int32_t,4>>(argv[2]);
 P.resize(N);
 for(U i=0;i<N;i++)for(int m=0;m<4;m++)P[i][m]=long(initial[i][m])*10000000L;
 }
 for(U i=0;i<N;i++){
  L k=keys[i];need(k<=UINT32_MAX&&!(k&0x20000)&&(!i||keys[i-1]<k));
  auto& z=address[k>>6];if(!z.mask)z.rank=i;
  z.mask|=1ULL<<(k%64);
 }
 findrow(0x5555,0x5555);
 for(U b=0;b<=M;b++){
  int c0=head(b);
  for(int i=7;i>0;i--)history[b]=2*history[b]+(head(b>>(2*i))^c0);
  for(int u=0;u<2;u++)for(int c=0;c<2;c++){
   int top[9]={},bottom[9]={c};U v=0;
   for(int k=1;k<=8;k++){
    U code=b>>(16-2*k)&3;
    top[k]=top[k-1]+(code&1);
    bottom[k]=max({top[k],bottom[k-1],top[k-1]+int((code>>1)==unsigned(u))});
    v=v*4+(code&2)+bottom[k]-bottom[k-1];
   }
   line[b][u][c]={v,U(bottom[8]-top[8])};
  }
 }

 vector<array<long,4>> R(N);
 int count=stoi(argv[3]);
 for(int it=0;it<count;it++){
 long minimum=LONG_MAX;
 long best=LONG_MAX;
 long bad=0;
 #pragma omp parallel for schedule(dynamic,8192) reduction(min:minimum,best) reduction(+:bad)
 for(U i=0;i<N;i++){
   U a=keys[i]>>16,b=keys[i]&M,j=findrow(b,a);
   if(j<i)continue;
   Side x,y;x.init(a,b);y.init(b,a);
   I lr[4],rl[4];
   for(int m=0;m<4;m++)lr[m]=rl[m]=I(1)<<125;
   for(U m=0;m<4;m++)for(U n=0;n<4;n++){
     long H=P[i][m]+P[j][n];
     minimum=min(minimum,H);
     need(H>=10000000);
     I slack=H*S-x.eval(m,n,head(b))-y.eval(n,m,head(b));
     bad+=slack<0;
     I cost=min(slack,I(H-10000000)*S);
     lr[m]=min(lr[m],cost);rl[n]=min(rl[n],cost);
     if(slack<I(H)*S/10000){
       I unit=I(H)*(S/1000000000000LL);
       best=min(best,long(slack/unit-(slack%unit<0)));
     }
   }
   if(it<count)for(int m=0;m<4;m++){
     auto change=[](I t){return long(t/(2*S)-(t%(2*S)<0));};
     R[i][m]=P[i][m]-change(lr[m]);
     if(j!=i)R[j][m]=P[j][m]-change(rl[m]);
     else need(lr[m]==rl[m]);
     need(abs(R[i][m])<(1L<<58)&&abs(R[j][m])<(1L<<58));
   }
 }
 cout<<"sweep "<<it<<" relative_floor "<<best<<" bad "<<bad<<" min_mass "<<minimum<<endl;
 if(it<count)P.swap(R);
 }
 if(string(argv[4])!="-"){
 ofstream out(argv[4],ios::binary);out.write((char*)P.data(),32L*N);out.close();need(bool(out));
 }
}

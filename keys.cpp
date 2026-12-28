// Generate sorted, complement-normalized output edges of all binary squares.
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <vector>
using namespace std;
using U=uint32_t;
U append_scan(U arm,int w,U letter,U& inc){
 U result=0;
 for(int i=w-1;i>=0;i--){
  U d=(arm>>(2*i))&3;
  U next=max({inc,d&1,U((d>>1)==letter)});
  result=4*result+(d&2)+(next-inc);
  inc=next-(d&1);
 }
 return result;
}
int main(int argc,char**argv){
 if(argc!=2)return 2;
 int h=atoi(argv[1]);if(h<1||h>8)return 2;
 vector<U> keys(1,0);
 for(int w=0;w<h;w++){
  U s=2*w,mask=(1u<<s)-1;
  vector<uint64_t> seen(((1ULL<<(4*w+4))+63)/64);
  for(U key:keys){
   U x=key>>s,y=key&mask;
   U shift=0xaaaaaaaaU&((1u<<(s+2))-1);
   for(U r=0;r<4;r++){
    U c=r&1,u=r>>1;
    U b=append_scan(y,w,u,c);
    for(U t=0;t<4;t++){
     U e=t&1,v=t>>1;
     U a=append_scan(x,w,v,e);
     U z=max({c,e,U(u==v)});
     U f=(a<<2)+2*u+z-e,g=(b<<2)+2*v+z-c;
     if(u){f^=shift;g^=shift;}
     U id=(f<<(s+2))|g;
     seen[id/64]|=1ULL<<(id%64);
    }
   }
  }
  keys.clear();
  for(size_t i=0;i<seen.size();i++)
    for(uint64_t b=seen[i];b;b&=b-1)keys.push_back(U(64*i+__builtin_ctzll(b)));
  cerr<<w+1<<" "<<keys.size()<<"\n";
 }
 for(uint64_t k:keys)cout.write((char*)&k,8);
 return cout.good()?0:1;
}

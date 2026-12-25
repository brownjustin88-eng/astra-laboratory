#include <immintrin.h>
#include <random>
#include <cstdio>
#include <chrono>
#include <algorithm>
#include <cassert>
using T=signed char;
__attribute__((noinline,optimize("no-tree-vectorize"))) int scalar(T*a,T*b,int n){int s=0;for(int i=0;i<n;i++)s+=a[i]*b[i];return s;}
__attribute__((noinline)) int base(T*a,T*b,int n){int s=0;for(int i=0;i<n;i++)s+=a[i]*b[i];return s;}
__attribute__((noinline)) int vec(T*a,T*b,int n){
 int s=0,i=0;auto z=_mm512_setzero_si512();
 for(;i+64<=n;i+=64){
 auto x=_mm512_loadu_si512(a+i),y=_mm512_loadu_si512(b+i);
 auto active=_mm512_cmpneq_epi8_mask(x,z)&_mm512_cmpneq_epi8_mask(y,z);
 auto opposite=_mm512_movepi8_mask(_mm512_xor_si512(x,y))&active;
 s+=__builtin_popcountll(active)-2*__builtin_popcountll(opposite);}
 for(;i<n;i++)s+=a[i]*b[i];return s;}
#include <vector>
struct Bits{unsigned long long active,negative;};
__attribute__((noinline)) void pack(T *a,Bits*p,int n){
 auto z=_mm512_setzero_si512();
 for(int i=0;i<n;i+=64){
 auto x=_mm512_loadu_si512(a+i);
 p[i/64]={_mm512_cmpneq_epi8_mask(x,z),_mm512_movepi8_mask(x)};}}
__attribute__((noinline)) int dot(Bits*a,Bits*b,int n){
 int s=0;for(int i=0;i<n/64;i++){
 auto m=a[i].active&b[i].active;auto u=m&(a[i].negative^b[i].negative);
 s+=__builtin_popcountll(m)-2*__builtin_popcountll(u);}
 return s;}
int main(){
 std::mt19937 rng(27);int max=1<<27;
 std::vector<T>a(max),b(max);std::vector<Bits>x(max/64),y(max/64);
 for(auto p:{a.data(),b.data()})for(int i=0;i<max;i++)p[i]=int(rng()%3)-1;
 std::vector<int> sizes;for(int n=64;n<=max;n*=2)sizes.push_back(n);
 puts("round,n,byte_ns,packed_ns,repack_ns");
 for(int r=0;r<9;r++){std::shuffle(sizes.begin(),sizes.end(),rng);
 for(int n:sizes){
 auto call=[&](int id){asm volatile("":::"memory");if(id==0)return vec(a.data(),b.data(),n);
 if(id==2){pack(a.data(),x.data(),n);pack(b.data(),y.data(),n);}
 return dot(x.data(),y.data(),n);};
 assert(call(2)==call(0));assert(call(1)==base(a.data(),b.data(),n));
 double t[3];int m=std::max(1,4000000/n);
 for(int k=0;k<3;k++){int id=(k+r)%3;int s=call(id);auto start=std::chrono::steady_clock::now();
 for(int j=0;j<m;j++)s+=call(id);
 asm volatile(""::"r"(s):"memory");
 t[id]=std::chrono::duration<double,std::nano>(std::chrono::steady_clock::now()-start).count()/m;}
 printf("%d,%d,%.4f,%.4f,%.4f\n",r,n,t[0],t[1],t[2]);}}
}

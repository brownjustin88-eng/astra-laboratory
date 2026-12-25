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
int main(int argc,char**argv){
 int seed=argc>1?atoi(argv[1]):25;
 std::mt19937 rng(seed);int max=1<<27;
 std::vector<T> A(max+512),B(max+512);
 auto a=A.data(),b=B.data();
 for(auto p:{a,b})for(int i=0;i<max+512;i++)p[i]=int(rng()%3)-1;
 std::vector<int> sizes{6,729,2187,6561,19683,59049,177147,531441,1594323,4782969,14348907,43046721,129140163};
 for(int n=8;n<=max;n*=2){sizes.push_back(n);if(n<max)sizes.push_back(n+n/2);}
 for(int n=128;n<=512;n++)sizes.push_back(n);
 std::sort(sizes.begin(),sizes.end());sizes.erase(unique(sizes.begin(),sizes.end()),sizes.end());
 for(int n:sizes)if(n<=512)assert(base(a,b,n)==vec(a,b,n)&&scalar(a,b,n)==vec(a,b,n));
 puts("seed,round,n,base_ns,vec_ns");for(int round=0;round<5;round++){
 std::shuffle(sizes.begin(),sizes.end(),rng);
 for(int n:sizes){if(n<128||n>512)continue;
 int reps=std::clamp(500000/n,1,200000);double t[2];
 int first=rng()%2;
 for(int k=0;k<2;k++){
 int id=k^first;auto f=id?vec:base;
 int sum=f(a,b,n);asm volatile(""::"r"(sum):"memory");
 auto start=std::chrono::steady_clock::now();
 for(int j=0;j<reps;j++)sum+=f(a+(j&255),b,n);
 asm volatile(""::"r"(sum):"memory");
 t[id]=std::chrono::duration<double,std::nano>(std::chrono::steady_clock::now()-start).count()/reps;
 }
 printf("%d,%d,%d,%.5f,%.5f\n",seed,round,n,t[0],t[1]);}fflush(stdout);}
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
// marks: A size na, B size nb, both contain 0; other marks distinct positions in 1..M, colored
int na,nb,M;
int pos[32]; // 0..na-2 A nonzero, na-1.. B nonzero ; total na+nb-2
int cnt[512];
int pen_of(int *p){
 memset(cnt,0,sizeof(cnt)); int pen=0;
 // A marks: 0 + p[0..na-2]; B: 0+p[na-1..]
 int A[16],B[16]; A[0]=0;B[0]=0;
 for(int i=0;i<na-1;i++)A[i+1]=p[i];
 for(int i=0;i<nb-1;i++)B[i+1]=p[na-1+i];
 for(int i=0;i<na;i++)for(int j=i+1;j<na;j++){int d=abs(A[i]-A[j]); if(++cnt[d]>1)pen++;}
 for(int i=0;i<nb;i++)for(int j=i+1;j<nb;j++){int d=abs(B[i]-B[j]); if(++cnt[d]>1)pen++;}
 return pen;
}
int main(int argc,char**argv){
 na=atoi(argv[1]);nb=atoi(argv[2]);M=atoi(argv[3]);long long iters=atoll(argv[4]);unsigned seed=atoi(argv[5]);
 srand(seed); int n=na+nb-2; int best=999; int bestp[32];
 for(long long restart=0;;restart++){
  // random distinct
  int used[512]={0};
  for(int i=0;i<n;i++){int v;do{v=1+rand()%M;}while(used[v]);used[v]=1;pos[i]=v;}
  int cur=pen_of(pos);
  for(long long it=0;it<iters;it++){
   double T=1.5*pow(0.02/1.5,(double)it/iters);
   int i=rand()%n; int old=pos[i]; int v=1+rand()%M;
   int clash=0; for(int j=0;j<n;j++)if(j!=i&&pos[j]==v)clash=1;
   if(clash)continue;
   pos[i]=v; int np=pen_of(pos);
   if(np<=cur||rand()/(double)RAND_MAX<exp(-(np-cur)/T))cur=np; else pos[i]=old;
   if(cur<best){best=cur;memcpy(bestp,pos,sizeof(pos));
     printf("restart %lld it %lld pen %d A:0",restart,it,best);
     for(int j=0;j<na-1;j++)printf(" %d",bestp[j]); printf(" B:0");
     for(int j=0;j<nb-1;j++)printf(" %d",bestp[na-1+j]); printf("\n");fflush(stdout);
     if(best==0)return 0;}
  }
  if(restart>200)return 0;
 }
}

/* Independent verifier (implementation 2): hardcoded witnesses, bitmask diffs.
   Also checks Sidon via pair sums (equivalent formulation) as a cross-check. */
#include <stdio.h>
#include <string.h>
static int A[6][13]={{0,3,10,11,28,34,47,61,73,77,82,-1,-1},
 {0,2,9,15,33,45,68,79,84,87,-1,-1,-1},
 {0,5,16,28,37,67,71,81,84,-1,-1,-1,-1},
 {0,2,6,16,23,38,51,56,81,82,90,93,-1},
 {0,3,10,16,34,36,45,57,82,96,97,101,-1},
 {0,5,9,15,26,33,55,67,75,98,111,112,114}};
static int B[6][8]={{0,20,22,60,75,-1,-1,-1},{0,28,29,49,76,86,90,-1},
 {0,7,29,31,49,64,89,90},{0,24,53,72,-1,-1,-1,-1},
 {0,17,70,92,100,-1,-1,-1},{0,19,80,110,-1,-1,-1,-1}};
static int na[6]={11,10,9,12,12,13}, nb[6]={5,7,8,4,5,4};
static int span[6]={82,90,90,93,101,114};
int main(void){
 for(int w=0;w<6;w++){
  unsigned char seen[512]={0};
  int mx=0;
  for(int i=0;i<na[w];i++){if(A[w][i]>mx)mx=A[w][i];
   for(int j=i+1;j<na[w];j++){int d=A[w][j]-A[w][i];
    if(d<=0||seen[d]){printf("FAIL A diff w=%d d=%d\n",w,d);return 1;}seen[d]=1;}}
  for(int i=0;i<nb[w];i++){if(B[w][i]>mx)mx=B[w][i];
   for(int j=i+1;j<nb[w];j++){int d=B[w][j]-B[w][i];
    if(d<=0||seen[d]){printf("FAIL B/common diff w=%d d=%d\n",w,d);return 1;}seen[d]=1;}}
  if(mx!=span[w]){printf("FAIL span w=%d %d!=%d\n",w,mx,span[w]);return 1;}
  /* pair-sum Sidon cross-check for A and B separately */
  for(int s=0;s<2;s++){
   unsigned char ss[512]={0}; int n=s?nb[w]:na[w];
   for(int i=0;i<n;i++)for(int j=i;j<n;j++){
    int v=(s?B[w][i]:A[w][i])+(s?B[w][j]:A[w][j]);
    if(ss[v]){printf("FAIL pair-sum w=%d s=%d v=%d\n",w,s,v);return 1;}ss[v]=1;}}
  printf("L(%d,%d) <= %d OK (C verifier)\n",na[w],nb[w],span[w]+1);
 }
 /* negative control: corrupt one mark in a copy and require detection */
 {
  unsigned char seen[512]={0}; int badA[11]={0,3,10,11,28,34,47,61,73,77,81};
  int detected=0;
  for(int i=0;i<11;i++)for(int j=i+1;j<11;j++){int d=badA[j]-badA[i];
   if(seen[d])detected=1;seen[d]=1;}
  for(int i=0;i<5;i++)for(int j=i+1;j<5;j++){int d=B[0][j]-B[0][i];
   if(seen[d])detected=1;seen[d]=1;}
  if(!detected){printf("FAIL negative control\n");return 1;}
  printf("negative control detected OK\n");
 }
 printf("ALL PASS (C)\n"); return 0;
}

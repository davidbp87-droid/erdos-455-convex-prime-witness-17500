#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
typedef struct{int p;int g;int idx;int parent;} State;
typedef struct{int p;int g;int idx;int parent; long long score;} Cand;
int cmpcand(const void*a,const void*b){ long long x=((Cand*)a)->score,y=((Cand*)b)->score; return (x>y)-(x<y); }
int main(int argc,char**argv){
 int N=atoi(argv[1]); int K=atoi(argv[2]); int BEAM=atoi(argv[3]); int BR=atoi(argv[4]); int Cscore=atoi(argv[5]);
 // odd sieve bitset
 int half=N/2+1; unsigned char*comp=calloc(half,1);
 for(int i=3;(long long)i*i<=N;i+=2) if(!comp[i/2]) for(long long j=1LL*i;j<=N;j+=2LL*i) comp[j/2]=1;
 int cap=N/10+1000000; int*P=malloc(cap*sizeof(int)); int np=0; P[np++]=2;
 for(int i=3;i<=N;i+=2) if(!comp[i/2]){ if(np>=cap){cap*=2;P=realloc(P,cap*sizeof(int));} P[np++]=i; }
 free(comp); fprintf(stderr,"primes %d\n",np);
 // prime index lookup via binary search for starts
 State*states=malloc(BEAM*sizeof(State)); int ns=0;
 states[ns++]=(State){3,1,1,-1};
 // twin starts sampled: every twin pair with p%997<20, cap
 for(int i=1;i<np-1 && ns<BEAM;i++){ if(P[i+1]-P[i]==2 && P[i]%997<20) states[ns++]=(State){P[i+1],2,i+1,-1}; }
 fprintf(stderr,"starts %d\n",ns);
 // history for reconstruction: store all layers (max BEAM each) - may be large; store p,g,parent as 3 ints
 int* hist=malloc((size_t)(K+1)*BEAM*3*sizeof(int));
 for(int i=0;i<ns;i++){hist[(2*BEAM+i)*3]=states[i].p;hist[(2*BEAM+i)*3+1]=states[i].g;hist[(2*BEAM+i)*3+2]=-1;}
 int* layer_ns=calloc(K+1,sizeof(int)); layer_ns[2]=ns;
 Cand*cand=malloc((size_t)BEAM*BR*sizeof(Cand));
 for(int length=2;length<K;length++){
   int nc=0;
   for(int s=0;s<ns;s++){
     int p=states[s].p,g=states[s].g,idx=states[s].idx;
     while(idx<np && P[idx]<p+g) idx++;
     for(int j=idx;j<idx+BR && j<np;j++){
       cand[nc]=(Cand){P[j],P[j]-p,j,s,(long long)P[j]+(long long)Cscore*(P[j]-p)}; nc++;
     }
   }
   if(!nc){fprintf(stderr,"dead at %d\n",length);break;}
   qsort(cand,nc,sizeof(Cand),cmpcand);
   int nn=0; static long long seen[8192];
   for(int i=0;i<8192;i++) seen[i]=-1;
   for(int i=0;i<nc && nn<BEAM;i++){
     long long key=((long long)cand[i].p<<32)|(unsigned)cand[i].g;
     unsigned h=(unsigned)(key*2654435761u)&8191;
     int dup=0; while(seen[h]!=-1){ if(seen[h]==key){dup=1;break;} h=(h+1)&8191; }
     if(dup) continue; seen[h]=key;
     states[nn++]=(State){cand[i].p,cand[i].g,cand[i].idx,cand[i].parent};
   }
   ns=nn; layer_ns[length+1]=ns;
   for(int i=0;i<ns;i++){hist[((length+1)*BEAM+i)*3]=states[i].p;hist[((length+1)*BEAM+i)*3+1]=states[i].g;hist[((length+1)*BEAM+i)*3+2]=states[i].parent;}
   if((length+1)%100==0){int best=states[0].p,ming=states[0].g;for(int i=0;i<ns;i++){if(states[i].p<best)best=states[i].p;if(states[i].g<ming)ming=states[i].g;}fprintf(stderr,"%d minp %d ming %d ns %d\n",length+1,best,ming,ns);}
 }
 int besti=0; for(int i=1;i<ns;i++) if(states[i].p<states[besti].p)besti=i;
 printf("length %d minp %d g %d\n",K,states[besti].p,states[besti].g);
 // reconstruct: need first term: sequence terms are p at each layer; layer2 p is second term, first = p-g
 int*seq=malloc((K+1)*sizeof(int)); int cur=besti;
 for(int length=K;length>=2;length--){ seq[length]=hist[(length*BEAM+cur)*3]; cur=hist[(length*BEAM+cur)*3+2]; }
 seq[1]=seq[2]-(hist[(2*BEAM+cur)*3+1]); // cur after loop? careful: when length=2 cur becomes parent -1, seq2 stored; need g of layer2 state: recompute below
 // Actually first term unknown if start twin: seq2-2 or 3-1=2. Determine: if seq2==3 first2 else seq2-2 (twin start) - but beam may have chosen start (3,1) only if seq2=3.
 seq[1]=(seq[2]==3?2:seq[2]-2);
 FILE*f=fopen("witness455.txt","w"); for(int i=1;i<=K;i++) fprintf(f,"%d\n",seq[i]); fclose(f);
 // table minp per length from hist
 f=fopen("table455.csv","w"); fprintf(f,"k,minp_beam\n");
 for(int length=2;length<=K;length++){int best=1<<30;for(int i=0;i<layer_ns[length];i++){int p=hist[(length*BEAM+i)*3];if(p<best)best=p;}fprintf(f,"%d,%d\n",length,best);}
 fclose(f);
 return 0;
}

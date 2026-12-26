// Exact g(k,n) enumeration with pruning:
//  (i) Chen et al. 2026: F(A) <= a_{k-1}*ceil(a_k/(k-1)) - a_k - 1
//  (ii) pair bound: gcd(a_i,a_j)=1 => F(A) <= a_i*a_j - a_i - a_j
//  (iii) Apery diameter: F(A) <= (a_1-1)*a_k - a_1
// Frobenius via Dijkstra (binary heap) on residues mod a_1.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
static int K,N,A[16],bestA[16];
static long best; static long long checked=0,pruned=0;
static int igcd(int a,int b){while(b){int t=a%b;a=b;b=t;}return a;}
static long frobenius(void){
    int m=A[0]; static long dist[8192]; static int heap[65536];
    for(int i=0;i<m;i++)dist[i]=LONG_MAX/4;
    dist[0]=0; int hn=0; heap[hn++]=0;
    while(hn){
        int u=heap[0]; heap[0]=heap[--hn];
        int i=0; for(;;){int l=2*i+1,r=l+1,s=i;
            if(l<hn&&dist[heap[l]]<dist[heap[s]])s=l;
            if(r<hn&&dist[heap[r]]<dist[heap[s]])s=r;
            if(s==i)break; int t=heap[i];heap[i]=heap[s];heap[s]=t;i=s;}
        for(int j=1;j<K;j++){int v=(u+A[j])%m; long nd=dist[u]+A[j];
            if(nd<dist[v]){dist[v]=nd; int c=hn++; heap[c]=v;
                while(c>0){int p=(c-1)/2; if(dist[heap[p]]<=dist[heap[c]])break;
                    int t=heap[p];heap[p]=heap[c];heap[c]=t;c=p;}}}
    }
    long mx=0; for(int i=0;i<m;i++){if(dist[i]>=LONG_MAX/8)return -2; if(dist[i]>mx)mx=dist[i];}
    return mx-m;
}
static void consider(void){
    int g=0; for(int i=0;i<K;i++)g=igcd(g,A[i]);
    if(g!=1)return;
    checked++; long f=frobenius();
    if(f>best){best=f;memcpy(bestA,A,sizeof(int)*K);}
}
// choose middle elements a_2..a_{k-2} (indices 1..K-3), ascending, >prev, <A[K-2]
static void recmid(int idx,int prev){
    if(idx==K-2){consider();return;}
    int remaining=(K-2)-idx; // positions idx..K-3
    for(int v=prev+1; v<=A[K-2]-remaining; v++){
        // pair bounds vs a_1, a_{k-1}, a_k, previous middles
        int ok=1;
        int others[16]; int no=0; others[no++]=A[0];
        for(int j=1;j<idx;j++)others[no++]=A[j];
        others[no++]=A[K-2]; others[no++]=A[K-1];
        for(int j=0;j<no;j++){int w=others[j];
            if(igcd(v,w)==1 && (long)v*w-v-w<=best){ok=0;break;}}
        if(!ok){pruned++;continue;}
        A[idx]=v; recmid(idx+1,v);
    }
}
int main(int argc,char**argv){
    K=atoi(argv[1]); int n0=atoi(argv[2]),n1=atoi(argv[3]);
    for(N=n0;N<=n1;N++){
        best=-1;checked=0;pruned=0;
        // seeds: consecutive top-k; multiples constructions
        for(int i=0;i<K;i++)A[i]=N-K+1+i;
        best=frobenius();memcpy(bestA,A,sizeof(int)*K);
        for(int d=2;d<=N;d++){
            int ok=1; for(int i=0;i<K-2;i++){A[i]=d*(i+1); if(A[i]>=N-1)ok=0;}
            A[K-2]=N-1;A[K-1]=N;
            if(!ok)continue;
            int g=0;for(int i=0;i<K;i++)g=igcd(g,A[i]); if(g!=1)continue;
            long f=frobenius(); if(f>best){best=f;memcpy(bestA,A,sizeof(int)*K);}
        }
        // enumerate a_k, a_{k-1} descending, then a_1, then middles
        for(int ak=N;ak>=K;ak--){
            for(int ak1=ak-1;ak1>=K-1;ak1--){
                long chen=(long)ak1*((ak+K-2)/(K-1))-ak-1;
                if(chen<=best){pruned++;continue;}
                A[K-2]=ak1;A[K-1]=ak;
                for(int a1=1;a1<=ak1-(K-2);a1++){
                    if((long)(a1-1)*ak-a1<=best){pruned++;continue;}
                    if(igcd(a1,ak)==1&&(long)a1*ak-a1-ak<=best){pruned++;continue;}
                    if(igcd(a1,ak1)==1&&(long)a1*ak1-a1-ak1<=best){pruned++;continue;}
                    A[0]=a1;
                    if(K==3){consider();}
                    else recmid(1,a1);
                }
            }
        }
        long lo=(long)((N-2)/(K-1))*(N-K+1)-1;
        printf("k=%d n=%d g=%ld dixmier_lo=%ld argmax=",K,N,best,lo);
        for(int i=0;i<K;i++)printf("%d%s",bestA[i],i+1<K?",":"");
        printf(" checked=%lld pruned=%lld\n",checked,pruned);fflush(stdout);
    }
    return 0;
}

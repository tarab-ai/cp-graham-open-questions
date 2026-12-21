/* Census enumerator for 34-primitive-girth.py --census / --census18.
   Extracted verbatim from the C_PRIM string of zk/_verify/V-01-checks.py
   (verification run V-01) in the project repository. */
/* V-01 independent enumeration of primitive graphs (minimal graphs without a matching cut).
   Generation: connected, completely decomposable (CD) graphs of girth >= g, grown one vertex at a time,
   deduplicated by an individualisation-refinement canonical form (twin pruning).  Every primitive graph G
   on n vertices is 2-connected and G - v is connected and CD, so G = (CD graph on n-1 vertices) + vertex.
   usage: v01_prim g nmax [allcount]
     allcount=1 : no CD filter (counts all connected graphs of girth >= g; for validation against OEIS). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint32_t u32; typedef uint64_t u64;
#define MAXN 20
static int N; /* current n */
static int popc(u32 x){return __builtin_popcount(x);}

/* ---------- canonical form ---------- */
static u32 best[MAXN]; static int have_best;
static void refine(const u32*adj,int n,int*col){
  /* col: values 0..k-1; refine to equitable partition, canonical relabelling of colours */
  for(;;){
    int k=0; for(int i=0;i<n;i++) if(col[i]+1>k) k=col[i]+1;
    /* signature: (col, counts per colour) */
    static int sig[MAXN][MAXN+1]; int ord[MAXN];
    for(int v=0;v<n;v++){ sig[v][0]=col[v]; for(int c=0;c<k;c++) sig[v][c+1]=0;
      for(u32 m=adj[v];m;m&=m-1){int u=__builtin_ctz(m); sig[v][col[u]+1]++;} ord[v]=v;}
    /* insertion sort by sig */
    for(int i=1;i<n;i++){int x=ord[i],j=i-1; while(j>=0 && memcmp(sig[ord[j]],sig[x],sizeof(int)*(k+1))>0){ord[j+1]=ord[j];j--;} ord[j+1]=x;}
    int nc[MAXN]; int c=0; nc[ord[0]]=0;
    for(int i=1;i<n;i++){ if(memcmp(sig[ord[i]],sig[ord[i-1]],sizeof(int)*(k+1))) c++; nc[ord[i]]=c; }
    int newk=c+1; memcpy(col,nc,sizeof(int)*n);
    if(newk==k) return;
  }
}
static void leaf(const u32*adj,int n,const int*col){
  int pos[MAXN]; for(int v=0;v<n;v++) pos[v]=col[v];
  u32 r[MAXN]; for(int v=0;v<n;v++){u32 m=0; for(u32 a=adj[v];a;a&=a-1){int u=__builtin_ctz(a); m|=1u<<pos[u];} r[pos[v]]=m;}
  if(!have_best || memcmp(r,best,sizeof(u32)*n)<0){ memcpy(best,r,sizeof(u32)*n); have_best=1; }
}
static void search(const u32*adj,int n,int*col){
  refine(adj,n,col);
  int k=0; for(int i=0;i<n;i++) if(col[i]+1>k) k=col[i]+1;
  if(k==n){ leaf(adj,n,col); return; }
  /* target cell: smallest colour with >=2 vertices */
  int cnt[MAXN]={0}; for(int i=0;i<n;i++) cnt[col[i]]++;
  int t=0; while(cnt[t]<2) t++;
  int tried[MAXN]; int nt=0;
  for(int v=0;v<n;v++) if(col[v]==t){
    int skip=0;
    for(int j=0;j<nt;j++){ int w=tried[j]; u32 a=adj[v]&~(1u<<w), b=adj[w]&~(1u<<v); if(a==b){skip=1;break;} }
    if(skip) continue; tried[nt++]=v;
    int c2[MAXN]; for(int u=0;u<n;u++) c2[u]= 2*col[u] + ((col[u]==t && u!=v)?1:0);
    /* compress */
    int used[2*MAXN+2]={0}; for(int u=0;u<n;u++) used[c2[u]]=1; int map[2*MAXN+2],z=0; for(int i=0;i<2*MAXN+2;i++){ if(used[i]) map[i]=z++; }
    for(int u=0;u<n;u++) c2[u]=map[c2[u]];
    search(adj,n,c2);
  }
}
static void canon(const u32*adj,int n,u32*out){
  int col[MAXN]; for(int i=0;i<n;i++) col[i]=0; have_best=0; search(adj,n,col); memcpy(out,best,sizeof(u32)*n);
}
/* ---------- hash set of canonical forms ---------- */
typedef struct { u32 *data; size_t cap, cnt; int n; } Set;
static u64 hsh(const u32*a,int n){u64 h=1469598103934665603ULL; for(int i=0;i<n;i++){h^=a[i]; h*=1099511628211ULL; h^=h>>29;} return h;}
static void set_init(Set*s,int n){s->n=n;s->cap=1<<16;s->cnt=0;s->data=calloc(s->cap*(n+1),sizeof(u32));}
static int set_add(Set*s,const u32*a);
static void set_grow(Set*s){ Set t; t.n=s->n; t.cap=s->cap*2; t.cnt=0; t.data=calloc(t.cap*(t.n+1),sizeof(u32));
  for(size_t i=0;i<s->cap;i++){u32*e=s->data+i*(s->n+1); if(e[0]) set_add(&t,e+1);} free(s->data); *s=t; }
static int set_add(Set*s,const u32*a){ if(2*(s->cnt+1)>s->cap) set_grow(s);
  size_t i=hsh(a,s->n)&(s->cap-1);
  for(;;){ u32*e=s->data+i*(s->n+1); if(!e[0]){ e[0]=1; memcpy(e+1,a,sizeof(u32)*s->n); s->cnt++; return 1; }
    if(!memcmp(e+1,a,sizeof(u32)*s->n)) return 0; i=(i+1)&(s->cap-1);} }

/* ---------- matching cuts ---------- */
/* find a bipartition of vertex set S (connected in adj) into nonempty A,B with every vertex having <=1 neighbour
   across; avoid: vertices that must have 0 neighbours across.  Returns 1 and A if found. */
static int ms_n; static const u32*ms_adj; static u32 ms_S, ms_avoid, ms_A;
static int ms_order[MAXN];
static int ms_rec(int i,u32 A,u32 B){
  if(i==ms_n){ if(A&&B){ms_A=A;return 1;} return 0; }
  int v=ms_order[i]; u32 nb=ms_adj[v]&ms_S;
  for(int side=0;side<2;side++){
    u32 A2=A,B2=B; if(side==0) A2|=1u<<v; else B2|=1u<<v;
    /* check v and its assigned neighbours */
    int ok=1; u32 assigned=A2|B2;
    for(u32 m=(nb|(1u<<v))&assigned;m&&ok;m&=m-1){int u=__builtin_ctz(m); u32 other=(A2>>u&1)?B2:A2;
      int lim=(ms_avoid>>u&1)?0:1; if(popc(ms_adj[u]&ms_S&other)>lim) ok=0;}
    if(ok && ms_rec(i+1,A2,B2)) return 1;
  }
  return 0;
}
static int matching_cut(const u32*adj,u32 S,u32 avoid,u32*Aout){
  /* BFS order from lowest vertex */
  int n=0; u32 seen=S&-S; int q[MAXN]; q[n++]=__builtin_ctz(S);
  for(int h=0;h<n;h++){ u32 nb=adj[q[h]]&S&~seen; seen|=nb; for(;nb;nb&=nb-1) q[n++]=__builtin_ctz(nb); }
  if(seen!=S) { fprintf(stderr,"matching_cut on disconnected set\n"); exit(1);}
  if(n<2) return 0;
  ms_n=n; memcpy(ms_order,q,sizeof(int)*n); ms_adj=adj; ms_S=S; ms_avoid=avoid;
  /* first vertex fixed in A */
  int r=ms_rec(0,0,0); /* symmetric; fine */
  if(r&&Aout) *Aout=ms_A; return r;
}
static u32 comp_of(const u32*adj,u32 S,int v){ u32 c=1u<<v, f=c; while(f){int u=__builtin_ctz(f); f&=f-1; u32 nb=adj[u]&S&~c; c|=nb; f|=nb;} return c; }
/* CD test of the subgraph induced on S, knowing that every subgraph avoiding vertex x is CD (x=-1: nothing known) */
static int cd(const u32*adj,u32 S,int x){
  while(S){
    int v = (x>=0 && (S>>x&1)) ? x : __builtin_ctz(S);
    u32 C=comp_of(adj,S,v); S&=~C;
    if(x>=0 && !(C>>x&1)) continue;            /* subgraph of the CD graph G - x */
    if(popc(C)<2) continue;
    u32 A; if(!matching_cut(adj,C,0,&A)) return 0;
    if(!cd(adj,A,x)) return 0; if(!cd(adj,C&~A,x)) return 0;
  }
  return 1;
}
static int girth(const u32*adj,int n){ int g=99; for(int s=0;s<n;s++){ int d[MAXN],p[MAXN],q[MAXN],h=0,t=0; for(int i=0;i<n;i++)d[i]=-1; d[s]=0;p[s]=-1;q[t++]=s;
  while(h<t){int u=q[h++]; for(u32 m=adj[u];m;m&=m-1){int w=__builtin_ctz(m); if(d[w]<0){d[w]=d[u]+1;p[w]=u;q[t++]=w;} else if(p[u]!=w){int c=d[u]+d[w]+1; if(c<g)g=c;}}}} return g; }

int main(int argc,char**argv){
  int g=atoi(argv[1]), nmax=atoi(argv[2]); int allcount=argc>3?atoi(argv[3]):0;
  Set lev; set_init(&lev,1); u32 one[1]={0}; set_add(&lev,one);
  printf("g=%d: n=1 connected graphs in class: 1\n",g);
  for(int n=1;n<nmax;n++){
    Set nxt; set_init(&nxt,n+1); Set prim; set_init(&prim,n+1);
    long cand=0;
    for(size_t i=0;i<lev.cap;i++){ u32*e=lev.data+i*(n+1); if(!e[0]) continue; const u32*adj=e+1;
      /* distances */
      int dist[MAXN][MAXN];
      for(int s=0;s<n;s++){ for(int t=0;t<n;t++) dist[s][t]=99; dist[s][s]=0; int q[MAXN],h=0,tt=0; q[tt++]=s; while(h<tt){int u=q[h++]; for(u32 m=adj[u];m;m&=m-1){int w=__builtin_ctz(m); if(dist[s][w]==99){dist[s][w]=dist[s][u]+1;q[tt++]=w;}}}}
      /* enumerate nonempty S with pairwise distance >= g-2 */
      for(u32 S=1;S<(1u<<n);S++){
        int ok=1; for(u32 m=S;m&&ok;m&=m-1){int u=__builtin_ctz(m); for(u32 m2=m&(m-1);m2;m2&=m2-1){int w=__builtin_ctz(m2); if(dist[u][w]<g-2){ok=0;break;}}}
        if(!ok) continue;
        u32 G[MAXN]; for(int u=0;u<n;u++) G[u]=adj[u]|((S>>u&1)?(1u<<n):0); G[n]=S; cand++;
        u32 full=(1u<<(n+1))-1;
        if(allcount){ u32 c[MAXN]; canon(G,n+1,c); set_add(&nxt,c); continue; }
        if(cd(G,full,n)){ u32 c[MAXN]; canon(G,n+1,c); set_add(&nxt,c); }
        else if(popc(S)>=2){
          /* G is not CD.  primitive iff no matching cut and every G-e is CD */
          int mind=99; for(int u=0;u<=n;u++) if(popc(G[u])<mind) mind=popc(G[u]); if(mind<2) continue;
          if(matching_cut(G,full,0,NULL)) continue;
          int prim_ok=1;
          for(int u=0;u<=n && prim_ok;u++) for(u32 m=G[u]&~((2u<<u)-1);m;m&=m-1){int w=__builtin_ctz(m);
              u32 H[MAXN]; memcpy(H,G,sizeof(u32)*(n+1)); H[u]&=~(1u<<w); H[w]&=~(1u<<u);
              if(!cd(H,full,-1)){prim_ok=0;break;} }
          if(prim_ok){ u32 c[MAXN]; canon(G,n+1,c); set_add(&prim,c); }
        }
      }
    }
    printf("n=%d: class graphs %zu (candidates %ld); primitive %zu\n",n+1,nxt.cnt,cand,prim.cnt);
    /* details of primitive graphs */
    for(size_t i=0;i<prim.cap;i++){ u32*e=prim.data+i*(n+2); if(!e[0]) continue; const u32*G=e+1; int m=0,mind=99,nonreg=0;
      for(int u=0;u<=n;u++){m+=popc(G[u]); if(popc(G[u])<mind) mind=popc(G[u]);} m/=2;
      u32 full=(1u<<(n+1))-1;
      for(int u=0;u<=n;u++) for(u32 mm=G[u]&~((2u<<u)-1);mm;mm&=mm-1){int w=__builtin_ctz(mm);
        u32 H[MAXN]; memcpy(H,G,sizeof(u32)*(n+1)); H[u]&=~(1u<<w); H[w]&=~(1u<<u);
        int r1=matching_cut(H,full,1u<<u,NULL), r2=matching_cut(H,full,1u<<w,NULL); if(!(r1&&r2)) nonreg++; }
      printf("  PRIM n=%d e=%d mindeg=%d girth=%d nonregular_edges=%d edges:",n+1,m,mind,girth(G,n+1),nonreg);
      for(int u=0;u<=n;u++) for(u32 mm=G[u]&~((2u<<u)-1);mm;mm&=mm-1) printf(" %d-%d",u,__builtin_ctz(mm)); printf("\n"); }
    fflush(stdout);
    free(lev.data); free(prim.data); lev=nxt;
  }
  return 0;
}

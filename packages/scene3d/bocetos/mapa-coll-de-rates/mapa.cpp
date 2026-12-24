#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include <thread>
#include <atomic>
#include <string>
#include <unordered_map>
using namespace std; typedef float f;
struct V{f x,y,z;};
static inline V operator+(V a,V b){return{a.x+b.x,a.y+b.y,a.z+b.z};} static inline V operator-(V a,V b){return{a.x-b.x,a.y-b.y,a.z-b.z};}
static inline V operator*(V a,f s){return{a.x*s,a.y*s,a.z*s};} static inline V operator*(V a,V b){return{a.x*b.x,a.y*b.y,a.z*b.z};}
static inline f dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;} static inline f len(V a){return sqrtf(dot(a,a));} static inline V norm(V a){return a*(1/max(1e-9f,len(a)));}
static inline V cross(V a,V b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};} static inline V mix(V a,V b,f t){return a+(b-a)*t;}
static inline f cl(f x,f a=0,f b=1){return x<a?a:x>b?b:x;} static inline f ss(f a,f b,f x){f t=cl((x-a)/(b-a));return t*t*(3-2*t);}
static inline f h2(int x,int y,int s=0){unsigned h=x*374761393u+y*668265263u+s*2246822519u;h=(h^(h>>13))*1274126177u;h^=h>>16;return (h&0xffffff)/16777216.f;}
static f ns(f x,f y,int s=0){int i=floorf(x),j=floorf(y);f u=x-i,v=y-j;u=u*u*(3-2*u);v=v*v*(3-2*v);return (h2(i,j,s)*(1-u)+h2(i+1,j,s)*u)*(1-v)+(h2(i,j+1,s)*(1-u)+h2(i+1,j+1,s)*u)*v;}
static f fb(f x,f y,int s=0){return ns(x,y,s)*.55f+ns(x*2.1f,y*2.1f,s+1)*.28f+ns(x*4.3f,y*4.3f,s+2)*.17f;}
enum M{TER=1,ROAD,LINEW,LEAF1,LEAF2,ALM,ORA,TRUNK,WALLW,ROOF,WIN,DOOR,STONE,CAP,SEA,CYP,BUSH,GRASS,POLE,TEX0,TEX1,TEX2,TEX3,DOME,AWN,FLOW,PATH,BLUE,GLASS};
struct T{V p[3],n[3];f uv[6];short m;int id;};
vector<T> G; int ID=1; bool OV=false; const f HV=1.45f; V EYE; f OS=1;
// relieve
const int NN=1251,FN=1001;vector<f> A(NN*NN),B(FN*FN);struct R3{f x,z,y;};vector<R3> Q;
static f bil(const vector<f>&g,int n,f half,f st,f x,f z){f X=cl((x+half)/st,0,n-1.001f),Z=cl((z+half)/st,0,n-1.001f);int i=X,j=Z;f u=X-i,v=Z-j;return (g[j*n+i]*(1-u)+g[j*n+i+1]*u)*(1-v)+(g[(j+1)*n+i]*(1-u)+g[(j+1)*n+i+1]*u)*v;}
static f dem(f x,f z){f a=max(fabsf(x),fabsf(z));f h=0;if(a<4990){for(int i=-1;i<2;i++)for(int j=-1;j<2;j++)h+=bil(A,NN,5000,8,x+i*7,z+j*7)*(i?1:2)*(j?1:2)/16.f;}if(a>4000){f g=bil(B,FN,32000,64,x,z);h=h+(g-h)*(a<4990?ss(4000,4900,a):1);}return h;}
unordered_map<int,vector<int>> HS;static int key(int i,int j){return i*20011+j;}
f RW=3.1f;
struct RD{f d,y,c;int i;};static RD road(f x,f z,f rad){RD r{1e9,0,0,-1};f sw=0,sc=0;int ci=floorf(x/20),cj=floorf(z/20),k=ceilf(rad/20);for(int i=ci-k;i<=ci+k;i++)for(int j=cj-k;j<=cj+k;j++){auto it=HS.find(key(i,j));if(it==HS.end())continue;for(int q:it->second){f dx=Q[q].x-x,dz=Q[q].z-z,d2=dx*dx+dz*dz;if(d2<r.d){r.d=d2;r.i=q;r.y=Q[q].y;}f w=1/((d2+2)*(d2+2));sw+=w;sc+=w*Q[q].y;}}
 if(r.i>=0){r.d=sqrtf(r.d);r.c=sc/sw;int a=max(0,r.i-1),b=min((int)Q.size()-1,r.i+1);f tx=Q[b].x-Q[a].x,tz=Q[b].z-Q[a].z,l=sqrtf(tx*tx+tz*tz);f al=((x-Q[r.i].x)*tx+(z-Q[r.i].z)*tz)/l;if(fabsf(al)<3)r.d=min(r.d,fabsf((x-Q[r.i].x)*tz-(z-Q[r.i].z)*tx)/l+ (fabsf(al)>1.2f?0.f:0.f));r.y+=al*(Q[b].y-Q[a].y)/l;}
 return r;}
vector<f> DC; // correccion carretera-DEM por muestra
static f terr(f x,f z,f h){if(OV)h/=HV;return cl((1-ss(395,440,h))*ss(.30f,.42f,fb(x/420,z/420,9)));}
struct HT{f h,d,w;};
static HT H(f x,f z,bool fine=true){f h=dem(x,z);RD r=road(x,z,60);f w=0;if(r.i>=0&&r.d<60){f c=0,sw=0;for(int k=-24;k<=24;k+=6){int q=cl(r.i+k,0,Q.size()-1);f g=expf(-k*k/200.f);c+=DC[q]*g;sw+=g;}h+=c/sw*(1-ss(16,58,r.d));}
 f t=terr(x,z,h);if(t>0&&!OV){f st=2.6f,q=h/st+.35f*fb(x/60,z/60,5),i=floorf(q),u=q-i;f u2=ss(.80f,.97f,u);f nh=h+(i+u2-q)*st;f wl=(u>.79f&&u<.98f)?1:0;f k=t*ss(5,9,r.i<0?99:r.d);if(k>.5f){h=nh;w=wl;}else h=h+(nh-h)*k;}
 if(!OV)h+=(fb(x/9,z/9,3)-.5f)*1.0f*ss(4,14,r.i<0?99:r.d)*(1-.7f*t);
 if(r.i>=0&&r.d<16){f k=1-ss(4.4f,OV?16:11,r.d);h=h+(r.y-.07f-h)*k;if(r.d<6)w=0;}
 return{h,r.i<0?99:r.d,w};}
static void tri(V a,V b,V c,int m,V na,V nb,V nc,f u0=0,f v0=0,f u1=0,f v1=0,f u2=0,f v2=0){T t;t.p[0]=a;t.p[1]=b;t.p[2]=c;t.n[0]=na;t.n[1]=nb;t.n[2]=nc;t.uv[0]=u0;t.uv[1]=v0;t.uv[2]=u1;t.uv[3]=v1;t.uv[4]=u2;t.uv[5]=v2;t.m=m;t.id=ID;G.push_back(t);}
static void quad(V a,V b,V c,V d,int m,f U=1,f W=1,f u0=0,f w0=0){V n=norm(cross(b-a,d-a));tri(a,b,c,m,n,n,n,u0,w0,u0+U,w0,u0+U,w0+W);tri(a,c,d,m,n,n,n,u0,w0,u0+U,w0+W,u0,w0+W);}
static bool cone_ok(V c,f r);
V FW,RT,UP;f FOV,ASP;static bool cone_ok(V c,f r){V d=c-EYE;f z=dot(d,FW);if(z<-r)return false;f k=max(z,0.f)*FOV;return fabsf(dot(d,RT))<k*ASP+r*1.6f+2&&fabsf(dot(d,UP))<k+r*1.6f+2;}
static void terrain(f cx,f cz,f half,f st,f inner,f drop){int n=2*half/st;vector<HT> g((n+1)*(n+1));vector<thread>t;atomic<int>jn{0};for(int k=0;k<4;k++)t.emplace_back([&]{int j;while((j=jn++)<=n)for(int i=0;i<=n;i++){f x=cx-half+i*st,z=cz-half+j*st;if(max(fabsf(x-cx),fabsf(z-cz))<inner-2*st-1){g[j*(n+1)+i]={0,99,0};continue;}
   if(!cone_ok({x,EYE.y-300,z},900+st*2)&&len(V{x-EYE.x,0,z-EYE.z})>200){g[j*(n+1)+i]={-9999,99,0};continue;}
   g[j*(n+1)+i]=H(x,z);g[j*(n+1)+i].h-=drop;}});for(auto&x:t)x.join();
 auto P=[&](int i,int j){auto&q=g[j*(n+1)+i];return V{cx-half+i*st,q.h,cz-half+j*st};};auto N=[&](int i,int j){int a=max(0,i-1),b=min(n,i+1),c=max(0,j-1),d=min(n,j+1);return norm(V{-(P(b,j).y-P(a,j).y)/((b-a)*st),1,-(P(i,d).y-P(i,c).y)/((d-c)*st)});};
 for(int j=0;j<n;j++)for(int i=0;i<n;i++){f x=cx-half+(i+.5f)*st,z=cz-half+(j+.5f)*st;if(max(fabsf(x-cx),fabsf(z-cz))<inner)continue;V a=P(i,j),b=P(i+1,j),c=P(i+1,j+1),d=P(i,j+1);if(min(min(a.y,b.y),min(c.y,d.y))<-900)continue;auto&A0=g[j*(n+1)+i],&B0=g[j*(n+1)+i+1],&C0=g[(j+1)*(n+1)+i+1],&D0=g[(j+1)*(n+1)+i];
  V na=N(i,j),nb=N(i+1,j),nc=N(i+1,j+1),nd=N(i,j+1);tri(a,b,c,TER,na,nb,nc,A0.d,A0.w,B0.d,B0.w,C0.d,C0.w);tri(a,c,d,TER,na,nc,nd,A0.d,A0.w,C0.d,C0.w,D0.d,D0.w);}}
// esferas
vector<V> IV[4];vector<int> IT[4];
static void ico(){f t=1.618034f;IV[0]={{-1,t,0},{1,t,0},{-1,-t,0},{1,-t,0},{0,-1,t},{0,1,t},{0,-1,-t},{0,1,-t},{t,0,-1},{t,0,1},{-t,0,-1},{-t,0,1}};for(auto&v:IV[0])v=norm(v);IT[0]={0,11,5,0,5,1,0,1,7,0,7,10,0,10,11,1,5,9,5,11,4,11,10,2,10,7,6,7,1,8,3,9,4,3,4,2,3,2,6,3,6,8,3,8,9,4,9,5,2,4,11,6,2,10,8,6,7,9,8,1};
 for(int l=1;l<4;l++){IV[l]=IV[l-1];for(size_t i=0;i<IT[l-1].size();i+=3){int a=IT[l-1][i],b=IT[l-1][i+1],c=IT[l-1][i+2];int q=IV[l].size();IV[l].push_back(norm(IV[l][a]+IV[l][b]));IV[l].push_back(norm(IV[l][b]+IV[l][c]));IV[l].push_back(norm(IV[l][c]+IV[l][a]));for(int v:{a,q,q+2,b,q+1,q,c,q+2,q+1,q,q+1,q+2})IT[l].push_back(v);}}}
static void ball(V c,V r,int m,int l,f bump,f seed){auto&v=IV[l];vector<V>p(v.size());for(size_t i=0;i<v.size();i++){V n=v[i];f d=1+bump*(ns(n.x*2.6f+seed*9+5,n.y*2.6f+n.z*2.1f+seed*5+5,7)*2-1)+(l>2?bump*.5f*(ns(n.x*7+seed*3+9,n.y*7+n.z*6+9,8)*2-1):0);p[i]=c+n*r*d;}for(size_t i=0;i<IT[l].size();i+=3){int a=IT[l][i],b=IT[l][i+1],d=IT[l][i+2];tri(p[a],p[b],p[d],m,v[a],v[b],v[d],seed,v[a].y,seed,v[b].y,seed,v[d].y);}}
static void cyl(V a,V b,f r0,f r1,int m,int n=7,f seed=0){V d=norm(b-a),u=norm(cross(d,fabsf(d.y)>.9f?V{1,0,0}:V{0,1,0})),w=cross(d,u);for(int i=0;i<n;i++){f p=2*M_PI*i/n,q=2*M_PI*(i+1)/n;V x=u*cosf(p)+w*sinf(p),y=u*cosf(q)+w*sinf(q);tri(a+x*r0,a+y*r0,b+y*r1,m,x,y,y,seed);tri(a+x*r0,b+y*r1,b+x*r1,m,x,y,x,seed);}}
static void box(V c,V X,V Y,V Z,int m){ // semiejes, c centro
 V p[8];for(int i=0;i<8;i++)p[i]=c+X*(i&1?1:-1)+Y*(i&2?1:-1)+Z*(i&4?1:-1);f lx=len(X)*2,ly=len(Y)*2,lz=len(Z)*2;
 quad(p[4],p[5],p[7],p[6],m,lx,ly);quad(p[1],p[0],p[2],p[3],m,lx,ly);quad(p[5],p[1],p[3],p[7],m,lz,ly);quad(p[0],p[4],p[6],p[2],m,lz,ly);quad(p[6],p[7],p[3],p[2],m,lx,lz);quad(p[0],p[1],p[5],p[4],m,lx,lz);}
static void tree(V c,int type,f s,f seed,f dist){int l=dist<28?3:dist<90?2:dist<400?1:0;ID++;f a=seed*6.28f;if(dist>400&&!OV){int m=type==0?LEAF1:type==1?LEAF2:type==2?ALM:type==3?ORA:CYP;if(type==4)ball(c+V{0,3.2f*s,0},{.8f*s,3.2f*s,.8f*s},m,0,0,seed);else ball(c+V{0,2.6f*s,0},{2.2f*s,2.0f*s,2.2f*s},m,0,.1f,seed);return;}
 auto bl=[&](f x,f y,f z,f r,f ry,int m){f q=cosf(a),w=sinf(a);ball(c+V{(x*q-z*w)*s,y*s,(x*w+z*q)*s},{r*s,ry*s,r*s},m,l,.13f,seed+x*.13f+z*.07f);};
 if(type==0){cyl(c-V{0,.4f,0},c+V{.35f*s,3.6f*s,.1f*s},.20f*s,.13f*s,TRUNK);cyl(c+V{.2f*s,2.3f*s,0},c+V{-1.0f*s,3.7f*s,.3f*s},.11f*s,.07f*s,TRUNK,5);bl(.3f,4.7f,.1f,1.75f,1.15f,LEAF1);bl(-1.15f,4.1f,.5f,1.25f,.85f,LEAF1);bl(1.5f,4.1f,-.3f,1.25f,.85f,LEAF1);bl(.2f,4.1f,-1.3f,1.15f,.8f,LEAF1);bl(.5f,4.0f,1.35f,1.15f,.8f,LEAF1);}
 else if(type==1){cyl(c-V{0,.4f,0},c+V{.15f*s,1.6f*s,0},.30f*s,.20f*s,TRUNK);bl(0,2.6f,0,1.3f,1.0f,LEAF2);bl(.95f,2.2f,.3f,.95f,.8f,LEAF2);bl(-.95f,2.3f,-.2f,1.0f,.8f,LEAF2);bl(.1f,2.2f,-.95f,.9f,.75f,LEAF2);bl(-.1f,2.2f,.95f,.9f,.75f,LEAF2);}
 else if(type==2){cyl(c-V{0,.4f,0},c+V{.1f*s,1.4f*s,0},.17f*s,.12f*s,TRUNK);cyl(c+V{.1f*s,1.2f*s,0},c+V{.9f*s,2.3f*s,.2f*s},.09f*s,.05f*s,TRUNK,5);cyl(c+V{.1f*s,1.2f*s,0},c+V{-.8f*s,2.4f*s,-.2f*s},.09f*s,.05f*s,TRUNK,5);bl(0,2.9f,0,1.15f,.95f,ALM);bl(1.0f,2.5f,.3f,.85f,.7f,ALM);bl(-1.0f,2.6f,-.2f,.9f,.72f,ALM);bl(.1f,2.5f,-1.0f,.85f,.7f,ALM);bl(-.1f,2.45f,1.0f,.85f,.7f,ALM);}
 else if(type==3){cyl(c-V{0,.4f,0},c+V{0,1.0f*s,0},.14f*s,.12f*s,TRUNK);bl(0,1.9f,0,1.25f,1.2f,ORA);bl(.5f,1.6f,.5f,.8f,.8f,ORA);bl(-.5f,1.7f,-.5f,.8f,.8f,ORA);}
 else {cyl(c-V{0,.3f,0},c+V{0,.8f*s,0},.12f*s,.1f*s,TRUNK);int k=l+1>3?3:l+1;ball(c+V{0,2.4f*s,0},{.85f*s,2.1f*s,.85f*s},CYP,k,.10f,seed);ball(c+V{0,4.3f*s,0},{.55f*s,2.0f*s,.55f*s},CYP,k,.10f,seed+.1f);}}
static void house(V c,V X,V Z,f w,f d,f h,f seed,bool det=true){ID++;f base=6;V Y{0,1,0};box(c+Y*((h-base)*.5f),X*(w/2),Y*((h+base)/2),Z*(d/2),WALLW);for(size_t i=G.size()-12;i<G.size();i++){G[i].uv[0]+=0;for(int k=0;k<3;k++){G[i].uv[k*2]=seed;G[i].uv[k*2+1]=G[i].p[k].y-c.y;}}
 f o=.35f,r=min(d,w)*.22f+.5f;V a=c+Y*h;V e0=a-X*(w/2+o)-Z*(d/2+o),e1=a+X*(w/2+o)-Z*(d/2+o),e2=a+X*(w/2+o)+Z*(d/2+o),e3=a-X*(w/2+o)+Z*(d/2+o),t0=a-X*(w/2+o)+Y*r,t1=a+X*(w/2+o)+Y*r;ID++;V dn=Y*.22f;quad(e3,e2,t1,t0,ROOF,w,d*.6f,seed*7);quad(e1,e0,t0,t1,ROOF,w,d*.6f,seed*7);quad(e3-dn,e2-dn,e2,e3,ROOF,w,.2f);quad(e1-dn,e0-dn,e0,e1,ROOF,w,.2f);ID++;V g0=a-X*(w/2),g1=a+X*(w/2);{V n=X*-1;V p=g0-Z*(d/2),q=g0+Z*(d/2),t=g0+Y*(r*.93f);tri(p,q,t,WALLW,n,n,n,seed,h,seed,h,seed,h);n=X;p=g1-Z*(d/2);q=g1+Z*(d/2);t=g1+Y*(r*.93f);tri(p,q,t,WALLW,n,n,n,seed,h,seed,h,seed,h);}
 if(!det)return;int fl=max(1,(int)(h/3.0f));
 auto face=[&](V o,V X,V N,f w){int nw=max(1,(int)(w/2.7f));for(int k=0;k<fl;k++)for(int i=0;i<nw;i++){f x=(i+.5f-nw*.5f)*w/nw;V p=o+X*x+Y*(k*3.0f)+N*.05f;ID++;if(k==0&&i==(int)(seed*nw)){quad(p+X*-.6f,p+X*.6f,p+X*.6f+Y*2.25f,p+X*-.6f+Y*2.25f,DOOR,seed,1);quad(p+X*-.75f-N*.02f,p+X*.75f-N*.02f,p+X*.75f+Y*2.42f-N*.02f,p+X*-.75f+Y*2.42f-N*.02f,CAP);continue;}
   V b=p+Y*1.05f;quad(b+X*-.62f-Y*.1f-N*.02f,b+X*.62f-Y*.1f-N*.02f,b+X*.62f+Y*1.42f-N*.02f,b+X*-.62f+Y*1.42f-N*.02f,CAP);ID++;quad(b+X*-.48f,b+X*.48f,b+X*.48f+Y*1.3f,b+X*-.48f+Y*1.3f,WIN,1,1);if(h2(i,k,seed*999)>.35f){for(int s:{-1,1}){V q=b+X*(s*.78f)+N*.05f;ID++;quad(q+X*-.27f,q+X*.27f,q+X*.27f+Y*1.32f,q+X*-.27f+Y*1.32f,BLUE,seed,1);}}
   if(k>0&&h2(i,k,seed*777)>.5f){ID++;V q=p+Y*.85f+N*.38f;box(q,X*.85f,Y*.06f,N*.38f,CAP);box(q+Y*.5f+N*.34f,X*.85f,Y*.03f,N*.03f,POLE);for(int s=-4;s<=4;s++)box(q+Y*.25f+N*.34f+X*(s*.2f),X*.015f,Y*.25f,N*.015f,POLE);for(int s=0;s<4;s++)ball(q+Y*.32f+N*.42f+X*(-.6f+s*.4f),{.2f,.17f,.15f},s%2?FLOW:BUSH,1,.2f,seed+s*.1f);}}};
 face(c+Z*(d/2),X,Z,w);face(c-Z*(d/2),X*-1,Z*-1,w);face(c+X*(w/2),Z*-1,X,d);face(c-X*(w/2),Z,X*-1,d);}
static void church(V c,V X,V Z,f s){V Y{0,1,0};house(c-Z*(9*s),X,Z,11*s,20*s,10*s,.03f,false);ID++;V t=c+X*(5.8f*s)+Z*(1.5f*s);box(t+Y*(8*s),X*(2.5f*s),Y*(11*s),Z*(2.5f*s),WALLW);for(size_t i=G.size()-12;i<G.size();i++)for(int k=0;k<3;k++){G[i].uv[k*2]=.55f;G[i].uv[k*2+1]=5;}
 ID++;box(t+Y*(19.2f*s),X*(2.8f*s),Y*(.3f*s),Z*(2.8f*s),CAP);ID++;box(t+Y*(21.6f*s),X*(2.0f*s),Y*(2.2f*s),Z*(2.0f*s),WALLW);for(size_t i=G.size()-12;i<G.size();i++)for(int k=0;k<3;k++){G[i].uv[k*2]=.55f;G[i].uv[k*2+1]=5;}for(int k=0;k<4;k++){V n=k==0?X:k==1?Z:k==2?X*-1:Z*-1,u=cross(Y,n);ID++;V o=t+Y*(20.2f*s)+n*(2.03f*s);quad(o-u*(.7f*s),o+u*(.7f*s),o+u*(.7f*s)+Y*(2.6f*s),o-u*(.7f*s)+Y*(2.6f*s),GLASS);}
 ID++;box(t+Y*(24.0f*s),X*(2.3f*s),Y*(.25f*s),Z*(2.3f*s),CAP);ID++;ball(t+Y*(24.3f*s),{2.0f*s,2.4f*s,2.0f*s},DOME,3,0,.2f);cyl(t+Y*(26.4f*s),t+Y*(28.4f*s),.08f*s,.05f*s,POLE);
 ID++;cyl(c-Z*(12*s)+Y*(10*s),c-Z*(12*s)+Y*(14*s),3.6f*s,3.6f*s,WALLW,20,.55f);ID++;ball(c-Z*(12*s)+Y*(14*s),{3.9f*s,3.9f*s,3.9f*s},DOME,3,0,.2f);
 ID++;V o=c+Z*(1.06f*s);quad(o-X*(1.4f*s),o+X*(1.4f*s),o+X*(1.4f*s)+Y*(4*s),o-X*(1.4f*s)+Y*(4*s),DOOR,.3f,1);ID++;for(int i=0;i<16;i++){f a=2*M_PI*i/16,b=2*M_PI*(i+1)/16;V q=o+Y*(7*s);tri(q,q+(X*cosf(a)+Y*sinf(a))*(1.1f*s),q+(X*cosf(b)+Y*sinf(b))*(1.1f*s),GLASS,Z,Z,Z);}}
static V rp(f d,f off,f up=0,V*Tn=0,V*Rn=0){f q=cl(d/2,0,Q.size()-1.01f);int i=q;f u=q-i;int a=max(0,i-1),b=min((int)Q.size()-1,i+2);V t=norm(V{Q[b].x-Q[a].x,Q[b].y-Q[a].y,Q[b].z-Q[a].z});V th=norm(V{t.x,0,t.z}),r{-th.z,0,th.x};if(Tn)*Tn=t;if(Rn)*Rn=r;return V{Q[i].x+(Q[i+1].x-Q[i].x)*u+r.x*off,Q[i].y+(Q[i+1].y-Q[i].y)*u+up,Q[i].z+(Q[i+1].z-Q[i].z)*u+r.z*off};}
static void strip(f d0,f d1,f o0,f o1,f up,int m,f st=2){int k0=d0/st,k1=d1/st;for(int k=k0;k<k1;k++){f a=k*st,b=a+st;V p=rp(a,o0,up),q=rp(b,o0,up),r=rp(b,o1,up),s=rp(a,o1,up);V n{0,1,0};tri(p,q,r,m,n,n,n,o0,a,o0,b,o1,b);tri(p,r,s,m,n,n,n,o0,a,o1,b,o1,a);}}
vector<unsigned char> TX[4];int TW=1024,THh=512;
int main(int c,char**v){string sc=v[1];int W=atoi(v[2]),Hh=atoi(v[3]);auto rd=[&](const char*n,void*p,size_t s){FILE*q=fopen(n,"rb");size_t r=fread(p,1,s,q);(void)r;fclose(q);};rd("near.f32",A.data(),A.size()*4);rd("far.f32",B.data(),B.size()*4);{FILE*q=fopen("road.f32","rb");R3 r;while(fread(&r,12,1,q)==1)Q.push_back(r);fclose(q);}for(int i=0;i<4;i++){TX[i].resize(TW*THh*3);rd(("tex"+to_string(i)+".raw").c_str(),TX[i].data(),TX[i].size());}
 ico();DC.resize(Q.size());for(size_t i=0;i<Q.size();i++){HS[key(floorf(Q[i].x/20),floorf(Q[i].z/20))].push_back(i);}
 f L=(Q.size()-1)*2.f;OV=sc=="ov";V SUN=OV?norm(V{.80f,.62f,-.12f}):sc=="pueblo"?norm(V{-.42f,.80f,.40f}):sc=="alto"?norm(V{.62f,.62f,.42f}):norm(V{.80f,.62f,-.22f});if(OV){for(auto&x:A)x*=HV;for(auto&x:B)x*=HV;for(auto&q:Q)q.y*=HV;}for(size_t i=0;i<Q.size();i++)DC[i]=Q[i].y-dem(Q[i].x,Q[i].z);V tg;FOV=.42f;f D=0;f off=1.5f;V rr;V Tt;
 // escenas: distancia, camara relativa (atras, lado, alto), mira (adelante, lado, alto)
 f ca[7]={-5.6f,.6f,2.4f,8,.2f,1.3f,.44f};
 if(sc=="pueblo"){D=40;}else if(sc=="bancal"){D=870;f q[7]={-5.4f,1.9f,2.5f,9,-1.0f,1.5f,.45f};memcpy(ca,q,28);}else if(sc=="curva"){D=2130;f q[7]={5.4f,-1.9f,2.1f,-6,.9f,1.0f,.48f};memcpy(ca,q,28);}else if(sc=="cornisa"){D=4890;f q[7]={-5.6f,2.1f,2.8f,10,-3.2f,1.1f,.47f};memcpy(ca,q,28);}else if(sc=="alto"){D=L-46;f q[7]={-5.6f,1.4f,2.3f,10,.2f,1.9f,.45f};memcpy(ca,q,28);}
 for(int i=0;i<7&&5+i<c;i++)ca[i]=atof(v[5+i]);if(c>12)D=atof(v[12]);
 V P0=rp(D,off,0,&Tt,&rr);V Th=norm(V{Tt.x,0,Tt.z});
 if(OV){EYE={-150,2500,-3450};tg={20,640,20};FOV=.40f;}else{EYE=P0+Th*ca[0]+rr*ca[1]+V{0,ca[2]+Tt.y*ca[0],0};tg=P0+Th*ca[3]+rr*ca[4]+V{0,ca[5]+Tt.y*ca[3],0};FOV=ca[6];}
 FW=norm(tg-EYE);RT=norm(cross(FW,{0,1,0}));UP=cross(RT,FW);ASP=(f)W/Hh;
 if(!OV){V Uu=cross(rr,Tt);Uu=norm(Uu);auto lo=[&](V p){return V{dot(p,Tt),dot(p,Uu),dot(p,rr)};};V e=lo(EYE-P0),w=lo(FW),u=lo(UP),s=lo(SUN);FILE*q=fopen((string(v[4])+".cam").c_str(),"w");fprintf(q,"%f %f %f %f %f %f %f %f %f %f %f %f %f\n",e.x+.46f,e.y,e.z,w.x,w.y,w.z,u.x,u.y,u.z,FOV,s.x,s.y,s.z);fclose(q);}
 V CC=OV?V{0,0,0}:P0;
 if(OV){terrain(0,-100,2700,10,0,0);terrain(0,-100,9000,60,2640,2);terrain(0,0,31000,240,8900,6);}
 else{terrain(CC.x,CC.z,90,.6f,0,0);terrain(CC.x,CC.z,420,3,89,.05f);terrain(CC.x,CC.z,3000,15,414,.6f);terrain(0,0,31000,128,2600,14);}
 // carretera
 ID++;if(OV){}else{f a=max(0.f,D-260),b=min(L,D+900);strip(a,b,-RW-.55f,RW+.55f,-.02f,PATH);ID++;strip(a,b,-RW,RW,.02f,ROAD);strip(a,b,-RW+.18f,-RW+.32f,.035f,LINEW);strip(a,b,RW-.32f,RW-.18f,.035f,LINEW);for(f d=floorf(a/8)*8;d<b;d+=8)strip(d,d+4,-.07f,.07f,.035f,LINEW);ID++;for(f d:{0.f})strip(0,a,-RW,RW,.3f,ROAD);strip(b,L,-RW,RW,.3f,ROAD);}
 auto gy=[&](f x,f z){return H(x,z).h;};
 // vegetacion
 V vc=OV?V{0,0,0}:EYE;auto veg=[&](f half,f st,f r0,f r1){int n=half/st;int bx=floorf(vc.x/st),bz=floorf(vc.z/st);for(int j=bz-n;j<=bz+n;j++)for(int i=bx-n;i<=bx+n;i++){f a=h2(i,j,1),b=h2(i,j,2),q=h2(i,j,3);f x=(i+.5f+(a-.5f)*.8f)*st,z=(j+.5f+(b-.5f)*.8f)*st;f ds=sqrtf((x-vc.x)*(x-vc.x)+(z-vc.z)*(z-vc.z));if(!OV&&(ds<r0||ds>=r1))continue;f h=dem(x,z);if(h<3)continue;if(!cone_ok({x,h,z},12*OS+20))continue;f t=terr(x,z,h);f dv=sqrtf((x-60)*(x-60)+(z+1290)*(z+1290));if(dv<230)continue;RD r=road(x,z,OV?60:16);if(r.i>=0&&r.d<(OV?34:6.8f))continue;
   f dn=fb(x/170,z/170,21);int ty;f s=.8f+.5f*q;if(t>.5f){int px=floorf(x/70+.6f*ns(x/90,z/90,4)),pz=floorf(z/60+.6f*ns(x/90,z/90,6));f k=h2(px,pz,31);f gx=(i+.5f)*st,gz=(j+.5f)*st;x=gx+(a-.5f)*st*.2f;z=gz+(b-.5f)*st*.2f;if(r.d<8&&!OV)continue;if(k<.42f)ty=2;else if(k<.62f)ty=1;else if(k<.80f)ty=3;else continue;if(q<.12f)continue;}
   else{f den=ss(.40f,.62f,dn)*(1-ss(640,760,OV?h/HV:h)*.8f);if(q>den*.9f+.05f)continue;ty=a<.86f?0:(a<.93f&&h<420?4:1);s*=.95f;}
   if(!OV){f sl=fabsf(gy(x+2,z)-gy(x-2,z))+fabsf(gy(x,z+2)-gy(x,z-2));if(sl>5.f)continue;}
   tree({x,OV?h-1:gy(x,z)-.1f,z},ty,s*OS,q,ds);}};
 if(OV){OS=9.5f;veg(2650,84,0,1e9);}else{veg(180,6.2f,0,170);veg(720,8.5f,170,700);veg(3000,19,700,3000);}
 // matorral y hierba cerca
 if(!OV)for(int i=0;i<26000;i++){f a=h2(i,1,50)*6.2832f,r=75*sqrtf(h2(i,2,50));f x=CC.x+Th.x*(ca[0]<0?30:-20)+r*cosf(a),z=CC.z+Th.z*(ca[0]<0?30:-20)+r*sinf(a);if(!cone_ok({x,CC.y,z},4))continue;HT h=H(x,z);if(h.d<RW+.75f||h.w>.1f)continue;f k=fb(x/7,z/7,70);if(sc=="pueblo"&&h.d<30)continue;if(k<.45f&&h.d>4.5f)continue;f q=h2(i,3,50);ID=1;if(q>.965f&&h.d>5){ID=900000+i;ball({x,h.h+.25f,z},{.55f+.4f*k,.42f+.3f*k,.55f+.4f*k},BUSH,2,.22f,q*20);continue;}
   for(int b=0;b<4;b++){f aa=h2(i,b,60)*6.28f,hh=.18f+.30f*h2(i,b,61);V p{x+.12f*cosf(aa),h.h-.03f,z+.12f*sinf(aa)};V s{.035f*sinf(aa),0,-.035f*cosf(aa)};V t=p+V{.13f*cosf(aa*3),hh,.13f*sinf(aa*3)};V n{0,1,0};tri(p-s,p+s,t,GRASS,n,n,n,q,0,q,0,q,1);if(q<.05f&&b==0)ball(t,{.05f,.05f,.05f},FLOW,0,0,q*20);}}
 // pueblo
 {bool nr=!OV&&len(V{CC.x-60,0,CC.z+1290})<900;f vs=OV?3.6f:1;if(OV||len(V{CC.x-60,0,CC.z+1290})<3500){
   if(OV){for(int i=0;i<40;i++){f a=i*2.399f,r=70+30*sqrtf(i);f x=90+r*cosf(a)*1.2f,z=-1340+r*sinf(a);RD q=road(x,z,60);if(q.i>=0&&q.d<36)continue;f o=floorf(h2(i,4,1)*2)*1.57f+.3f;V X{cosf(o),0,sinf(o)},Z{-sinf(o),0,cosf(o)};house({x,dem(x,z),z},X,Z,(7+3*h2(i,5))*vs,(7+2*h2(i,6))*vs,(5+3*h2(i,7))*vs,h2(i,8),false);}church({120,dem(120,-1370),-1370},{-1,0,0},{0,0,-1},4.2f);}
   else{f d=1;for(int s:{-1,1}){d=2;int k=0;while(d<330){f w=6.2f+3*h2(k,s,80),h=5.9f+3.1f*floorf(h2(k,s,81)*1.99f)+.5f*h2(k,s,83);V t,r;V p=rp(d+w/2,s*(RW+2.0f+4.5f),0,&t,&r);V th=norm(V{t.x,0,t.z});RD q=road(p.x,p.z,40);if(q.d>7.2f&&!(d>66&&d<112&&s==-1))house(p,s>0?th:th*-1.f,s>0?r*-1:r,w+.05f,9,h,h2(k,s,82),nr);d+=w;k++;}}
     for(int i=0;i<60;i++){f a=i*2.399f,r=34+22*sqrtf(i);f x=70+r*cosf(a)*1.2f,z=-1300+r*sinf(a);RD q=road(x,z,60);if(q.i>=0&&q.d<19)continue;f o=.3f+floorf(h2(i,4,1)*2)*1.57f;V X{cosf(o),0,sinf(o)},Z{-sinf(o),0,cosf(o)};house({x,gy(x,z),z},X,Z,8+3*h2(i,5),8+2*h2(i,6),6+3*h2(i,7),h2(i,8),false);}
     V t,r;V p=rp(96,-15,0,&t,&r);V q=norm(rp(48,0)-p);q=norm(V{q.x,0,q.z});p.y=rp(96,0).y;church(p,V{q.z,0,-q.x}*-1.f,q,.92f);
     if(nr){f a=0,b=330;for(int s:{-1,1}){ID++;for(f d=a;d<b;d+=2){V p=rp(d,s*(RW+.35f),.13f),q=rp(d+2,s*(RW+.35f),.13f),u=rp(d+2,s*(RW+2.1f),.13f),w=rp(d,s*(RW+2.1f),.13f);quad(p,q,u,w,PATH,2,2);V n{0,1,0};for(int e=2;e>0;e--)for(int k=0;k<3;k++)G[G.size()-e].n[k]=n;quad(p-V{0,.2f,0},q-V{0,.2f,0},q,p,CAP);}}
      for(int i=0;i<14;i++){f d=10+i*17;int s=i%2?1:-1;V p=rp(d,s*(RW+.8f),.1f);ID++;cyl(p,p+V{0,4.2f,0},.06f,.045f,POLE);V r;rp(d,0,0,0,&r);cyl(p+V{0,4.1f,0},p+V{0,4.35f,0}-r*(s*.7f),.04f,.03f,POLE,5);ID++;ball(p+V{0,4.25f,0}-r*(s*.8f),{.2f,.24f,.2f},CAP,2,0,.1f);}
      // banderines
      for(int i=0;i<5;i++){f d=26+i*13;V a0=rp(d,-RW-2.1f,6.0f),b0=rp(d+3,RW+2.1f,6.2f);ID++;V pr=a0;for(int k=1;k<=22;k++){f u=k/22.f;V p=mix(a0,b0,u)-V{0,1.0f*4*u*(1-u)*.8f,0};cyl(pr,p,.012f,.012f,POLE,3);V m=mix(pr,p,.5f),dd=p-pr;ID++;V n=norm(cross(dd,{0,1,0}));int mt=k%4==0?FLOW:k%4==1?AWN:k%4==2?BLUE:CAP;tri(pr,p,m-V{0,.36f,0},mt,n,n,n,.9f);pr=p;}}
      for(int i=0;i<8;i++){f d=14+i*19;int s=i%2?-1:1;V p=rp(d,s*(RW+1.3f),.13f);ID++;cyl(p,p+V{0,.45f,0},.25f,.32f,ROOF,10,.4f);ball(p+V{0,.8f,0},{.42f,.45f,.42f},i%3?BUSH:ORA,2,.2f,i*.1f);}
     }}}}
 // pretiles de piedra, muros y senales
 if(!OV&&sc!="pueblo"){for(f d=max(1500.f,D-120);d<min(L-70,D+600);d+=3.1f){V t,r;V p=rp(d,0,0,&t,&r);f a=dem(p.x-r.x*22,p.z-r.z*22),b=dem(p.x+r.x*22,p.z+r.z*22);int s=a<b?-1:1;if(fabsf(a-b)<5)continue;V q=rp(d,s*(RW+.75f),0,&t,&r);RD z=road(q.x,q.z,20);if(z.d<RW+.5f)continue;ID++;box(q+V{0,.25f,0},t*1.15f,V{0,.42f,0},r*.21f,STONE);ID++;box(q+V{0,.70f,0},t*1.19f,V{0,.06f,0},r*.25f,CAP);}
  for(f d=floorf(max(1000.f,D-100)/50)*50;d<D+500;d+=50){V t,r;for(int s:{-1,1}){V q=rp(d+10,s*(RW+.35f),0,&t,&r);ID++;box(q+V{0,.4f,0},t*.05f,V{0,.5f,0},r*.06f,CAP);ID++;box(q+V{0,.72f,0},t*.055f,V{0,.08f,0},r*.065f,FLOW);}}}
 auto sign=[&](f d,f of,int tx,f w,f h,f up){V t,r;V p=rp(d,of,0,&t,&r);V th=norm(V{t.x,0,t.z});p.y=gy(p.x,p.z);ID++;cyl(p-V{0,.3f,0}+r*(w*.32f),p+V{0,up+h,0}+r*(w*.32f),.045f,.045f,POLE);cyl(p-V{0,.3f,0}-r*(w*.32f),p+V{0,up+h,0}-r*(w*.32f),.045f,.045f,POLE);ID++;V o=p+V{0,up,0}-th*.07f;quad(o-r*(w/2),o+r*(w/2),o+r*(w/2)+V{0,h,0},o-r*(w/2)+V{0,h,0},tx);ID++;V k=o+th*.03f;quad(k-r*(w/2+.05f)-V{0,.05f,0},k+r*(w/2+.05f)-V{0,.05f,0},k+r*(w/2+.05f)+V{0,h+.05f,0},k-r*(w/2+.05f)+V{0,h+.05f,0},POLE);};
 if(sc=="bancal")sign(D+13,RW+1.8f,TEX0,1.9f,.95f,1.0f);
 if(sc=="cornisa")sign(D+15,RW+1.5f,TEX1,1.9f,.95f,1.0f);
 if(sc=="alto"){V t,r;V p=rp(D+24,0,0,&t,&r);V th=norm(V{t.x,0,t.z});for(int s:{-1,1}){ID++;V q=p+r*(s*(RW+1.4f));box(q+V{0,2.4f,0},r*.45f,V{0,2.9f,0},th*.45f,AWN);}ID++;V o=p+V{0,4.6f,0}-th*.5f;f w=RW+1.9f;box(p+V{0,5.4f,0},r*w,V{0,.85f,0},th*.45f,AWN);ID++;o=p+V{0,4.55f,0}-th*.47f;quad(o-r*w,o+r*w,o+r*w+V{0,1.7f,0},o-r*w+V{0,1.7f,0},TEX2);
  sign(D+15,RW+2.4f,TEX3,2.2f,1.1f,1.0f);V h=rp(D+40,-13,0,&t,&r);house(h,norm(V{t.x,0,t.z})*-1.f,r,14,8,4.2f,.05f,true);for(int i=0;i<4;i++){V q=rp(D+30+i*4.5f,-6.7f,0,&t,&r);ID++;cyl(q,q+V{0,2.4f,0},.03f,.03f,POLE);ID++;cyl(q+V{0,2.0f,0},q+V{0,2.6f,0},1.5f,.05f,i%2?AWN:CAP,10);ID++;cyl(q+V{0,.70f,0},q+V{0,.75f,0},.5f,.5f,CAP,12);}
  for(int i=0;i<6;i++){int s=i%2?1:-1;V q=rp(D+8+i/2*6,s>0?RW+5.2f:-RW-1.2f,0,&t,&r);ID++;cyl(q,q+V{0,4.6f,0},.05f,.035f,POLE);ID++;V a=q+V{0,4.5f,0},b=q+V{0,3.0f,0},u=norm(V{t.x,0,t.z})*-.9f;V n=r;tri(a,b,b+u,i%3==0?AWN:i%3==1?BLUE:FLOW,n,n,n,.9f);tri(a,b+u,a+u,i%3==0?AWN:i%3==1?BLUE:FLOW,n,n,n,.9f);}}
 fprintf(stderr,"%s tris %zu P0 %.0f %.0f %.0f\n",sc.c_str(),G.size(),P0.x,P0.y,P0.z);
 // sombra
 const int SN=OV?3072:4096;f SR=OV?2900:75;V sc0=OV?V{0,350,0}:CC+Th*(ca[0]<0?48.f:-38.f);V sr=norm(cross(SUN,{0,1,0})),su=cross(sr,SUN);vector<f> SM(SN*SN,-1e9);
 {vector<thread>t;for(int k=0;k<4;k++)t.emplace_back([&,k]{int y0=SN*k/4,y1=SN*(k+1)/4;for(auto&q:G){f X[3],Y[3],Z[3];for(int i=0;i<3;i++){V d=q.p[i]-sc0;X[i]=(dot(d,sr)/SR*.5f+.5f)*SN;Y[i]=(dot(d,su)/SR*.5f+.5f)*SN;Z[i]=dot(d,SUN);}int a=max(0.f,min(X[0],min(X[1],X[2]))),b=min(SN-1.f,max(X[0],max(X[1],X[2])));int e=max((f)y0,min(Y[0],min(Y[1],Y[2]))),g=min(y1-1.f,max(Y[0],max(Y[1],Y[2])));if(a>b||e>g)continue;f D=(Y[1]-Y[2])*(X[0]-X[2])+(X[2]-X[1])*(Y[0]-Y[2]);if(fabsf(D)<1e-7f)continue;for(int y=e;y<=g;y++)for(int x=a;x<=b;x++){f u=((Y[1]-Y[2])*(x+.5f-X[2])+(X[2]-X[1])*(y+.5f-Y[2]))/D,w=((Y[2]-Y[0])*(x+.5f-X[2])+(X[0]-X[2])*(y+.5f-Y[2]))/D,s=1-u-w;if(u<0||w<0||s<0)continue;f z=u*Z[0]+w*Z[1]+s*Z[2];if(z>SM[y*SN+x])SM[y*SN+x]=z;}}});for(auto&x:t)x.join();}
 struct PX{f z;V n;f u,v;int id;short m;};vector<PX> PB(W*Hh,PX{1e9,{0,0,0},0,0,0,0});
 {vector<thread>t;for(int k=0;k<8;k++)t.emplace_back([&,k]{int y0=Hh*k/8,y1=Hh*(k+1)/8;for(auto&q:G){V C[3];f mn=1e9;for(int i=0;i<3;i++){V d=q.p[i]-EYE;C[i]={dot(d,RT),dot(d,UP),dot(d,FW)};mn=min(mn,C[i].z);}struct VV{V p,n;f u,v;};VV pl[4];int n=0;const f NZ=.25f;if(mn>=NZ){for(int i=0;i<3;i++)pl[n++]={C[i],q.n[i],q.uv[i*2],q.uv[i*2+1]};}else{for(int i=0;i<3;i++){int j=(i+1)%3;bool a=C[i].z>=NZ,b=C[j].z>=NZ;if(a)pl[n++]={C[i],q.n[i],q.uv[i*2],q.uv[i*2+1]};if(a!=b){f s=(NZ-C[i].z)/(C[j].z-C[i].z);pl[n++]={mix(C[i],C[j],s),mix(q.n[i],q.n[j],s),q.uv[i*2]+(q.uv[j*2]-q.uv[i*2])*s,q.uv[i*2+1]+(q.uv[j*2+1]-q.uv[i*2+1])*s};}}}
   for(int tt=2;tt<n;tt++){VV*p[3]={&pl[0],&pl[tt-1],&pl[tt]};f X[3],Y[3],I[3];for(int i=0;i<3;i++){I[i]=1/p[i]->p.z;X[i]=(p[i]->p.x*I[i]/FOV*Hh+W)*.5f;Y[i]=(-p[i]->p.y*I[i]/FOV+1)*.5f*Hh;}int a=max(0.f,min(X[0],min(X[1],X[2]))),b=min(W-1.f,max(X[0],max(X[1],X[2])));int e=max((f)y0,min(Y[0],min(Y[1],Y[2]))),g=min(y1-1.f,max(Y[0],max(Y[1],Y[2])));if(a>b||e>g)continue;f D=(Y[1]-Y[2])*(X[0]-X[2])+(X[2]-X[1])*(Y[0]-Y[2]);if(fabsf(D)<1e-9f)continue;
    for(int y=e;y<=g;y++)for(int x=a;x<=b;x++){f u=((Y[1]-Y[2])*(x+.5f-X[2])+(X[2]-X[1])*(y+.5f-Y[2]))/D,w=((Y[2]-Y[0])*(x+.5f-X[2])+(X[0]-X[2])*(y+.5f-Y[2]))/D,s=1-u-w;if(u<-1e-5f||w<-1e-5f||s<-1e-5f)continue;f iz=u*I[0]+w*I[1]+s*I[2];f z=1/iz;PX&o=PB[y*W+x];if(z>=o.z)continue;f a0=u*I[0]*z,a1=w*I[1]*z,a2=s*I[2]*z;o.z=z;o.n=p[0]->n*a0+p[1]->n*a1+p[2]->n*a2;o.u=p[0]->u*a0+p[1]->u*a1+p[2]->u*a2;o.v=p[0]->v*a0+p[1]->v*a1+p[2]->v*a2;o.id=q.id;o.m=q.m;}}}});for(auto&x:t)x.join();}
 vector<unsigned char> O(W*Hh*4);atomic<int> yy{0};vector<thread>t;V fog{.74f,.87f,.95f};int RR=max(1,W/1500);
 for(int k=0;k<4;k++)t.emplace_back([&]{int y;while((y=yy++)<Hh)for(int x=0;x<W;x++){PX&p=PB[y*W+x];unsigned char*o=&O[(y*W+x)*4];if(p.m==0){o[3]=0;
   continue;}
  f uu=(2*(x+.5f)-W)/Hh*FOV,vv=-(2*(y+.5f)-Hh)/(f)Hh*FOV;V dr=FW+RT*uu+UP*vv;V P=EYE+dr*p.z;V n=norm(p.n);V vd=norm(dr);if(dot(n,vd)>.15f&&p.m!=TER&&p.m!=GRASS)n=n*-1;f ds=p.z;V C{.5f,.5f,.5f};f soft=.10f;bool leaf=false;f gl=0;f nz=OV?1/6.f:1;
  switch(p.m){case TER:{f h=OV?P.y/HV:P.y;f sl=1-n.y;f a=fb(P.x/38*nz,P.z/38*nz,41),b=fb(P.x/6*nz,P.z/6*nz,43);f te=terr(P.x,P.z,h);if(h<1.5f&&ds>3000){C={.16f,.55f,.74f};f g=ns(P.x/500,P.z/90,3);if(g>.62f)C=C*1.12f;n={0,1,0};break;}
    V g1{.50f,.66f,.24f},g2{.64f,.73f,.31f},g3{.36f,.55f,.24f},dry{.86f,.77f,.44f};C=a<.42f?g3:a<.58f?g1:g2;if(b>.60f)C=mix(C,dry,.45f);if(b<.36f)C=C*.92f;
    if(te>.5f){int px=floorf(P.x/70+.6f*ns(P.x/90,P.z/90,4)),pz=floorf(P.z/60+.6f*ns(P.x/90,P.z/90,6));f k=h2(px,pz,31);V fc=k<.42f?V{.74f,.68f,.36f}:k<.62f?V{.80f,.62f,.40f}:k<.8f?V{.58f,.70f,.30f}:k<.9f?V{.78f,.76f,.36f}:V{.50f,.68f,.26f};f fu=sinf((P.x*.7f+P.z*.7f)*2.2f);if(ds<160&&k>.42f&&k<.62f)fc=fc*(fu>.2f?1.f:.93f);C=mix(fc,C,b>.6f?.5f:.12f);}
    V rk{.86f,.80f,.69f};f rs=ss(.20f,.30f,sl+.16f*(b-.5f)+(h>520?.05f:0));if(rs>0){f st=ns(P.y*1.1f*nz+3*a,(P.x+P.z)*.03f*nz,11);V r2=st>.56f?rk:st>.36f?rk*.92f:V{.72f,.66f,.60f};if(ds<260&&!OV){f ly=(P.y+.9f*fb(P.x/5,P.z/5,17))/1.25f;int li2=floorf(ly);f fy=ly-li2;f wd=1.6f+1.8f*h2(li2,1,3);f qx=(P.x*.75f-P.z*.65f+.5f*ns(P.y*1.5f,P.x*.4f,5))/wd+h2(li2,2,3);int qi=floorf(qx);f fx=qx-qi;r2=rk*(.88f+.17f*h2(li2,qi,7));if(fy>.86f)r2=r2*1.07f;f e=min(fy*1.25f,min(fx,1-fx)*wd);if(e<.05f)r2=r2*.70f;}C=mix(C,r2,rs>.5f?1.f:rs*.6f);}
    if(p.v>.45f&&ds<700){f r=P.y/.30f;int ri=floorf(r);f q=(P.x+P.z*.6f)/.62f+.5f*(ri&1)+.3f*h2(ri,3);int qi=floorf(q);f e=min(min(r-ri,1-(r-ri))*.30f,min(q-qi,1-(q-qi))*.62f);f v=.88f+.2f*h2(ri,qi,5);C=V{.82f,.75f,.64f}*v;if(e<.035f&&ds<130)C=C*.72f;}
    if(p.u<4.6f&&ds<900&&!OV)C=mix(C,V{.80f,.72f,.54f},.6f*(1-ss(3.6f,4.6f,p.u+(b-.5f)*1.4f)));
    if(ds>2500&&!OV&&h>3){f q=fb(P.x/140,P.z/140,21);if(q>.52f)C=mix(C,V{.27f,.47f,.24f},.75f);}break;}
   case ROAD:{f a=fb(P.x/3,P.z/3,51);C=V{.47f,.48f,.52f}*(a>.60f?1.05f:a<.36f?.95f:1.f);f ax=fabsf(p.u);if(fabsf(ax-1.45f)<.35f)C=C*1.035f;if(ns(P.x*9,P.z*9,5)>.80f&&ds<25)C=C*1.07f;break;}
   case LINEW:C={.97f,.97f,.93f};break;case PATH:{C={.80f,.73f,.60f};if(sc=="pueblo"){C={.84f,.79f,.71f};f a=P.x*1.6f,b=P.z*1.6f;if(ds<40&&min(a-floorf(a),b-floorf(b))<.05f)C=C*.88f;}break;}
   case LEAF1:leaf=true;C=mix(V{.25f,.50f,.22f},V{.36f,.60f,.25f},h2(p.id,1));break;case LEAF2:leaf=true;C=mix(V{.50f,.62f,.42f},V{.58f,.68f,.46f},h2(p.id,1));break;case ALM:leaf=true;C=mix(V{1.f,.80f,.86f},V{1.f,.92f,.93f},h2(p.id,1));break;case ORA:leaf=true;C=V{.24f,.52f,.20f};break;case CYP:leaf=true;C={.18f,.42f,.24f};break;case BUSH:leaf=true;C=mix(V{.38f,.58f,.26f},V{.55f,.62f,.42f},h2(p.id,1));break;
   case GRASS:C=mix(V{.44f,.62f,.22f},V{.84f,.78f,.42f},h2((int)(p.u*4000),2)>.6f?.8f:.1f)*(.82f+.28f*p.v);n={0,1,0};break;case FLOW:C=p.u>.8f&&p.u<1?V{.93f,.25f,.22f}:h2(p.id,3)>.4f?V{.95f,.27f,.24f}:V{.99f,.80f,.25f};break;case TRUNK:C={.47f,.34f,.25f};break;
   case WALLW:{f s=p.u;C=s<.40f?V{1.f,.97f,.90f}:s<.58f?V{.98f,.88f,.68f}:s<.74f?V{.96f,.78f,.60f}:s<.88f?V{.99f,.93f,.80f}:V{.90f,.68f,.52f};if(p.v<.9f&&!OV)C=C*.86f;if(fb(P.x*.7f+P.z*.7f,P.y*.7f,9)>.66f)C=C*.965f;break;}
   case ROOF:{C={.87f,.47f,.30f};if(!OV&&ds<140){f a=p.u*3.2f;f q=a-floorf(a);C=C*(q<.28f?.82f:1.f);f b=p.v*2.4f;if(b-floorf(b)<.10f)C=C*.9f;C=C*(.94f+.12f*h2(floorf(a),floorf(b),4));}break;}
   case WIN:{C={.38f,.56f,.68f};f a=fabsf(p.u-.5f),b=fabsf(p.v-.5f);if(a<.045f||a>.45f||b>.46f)C={.98f,.96f,.90f};else if(p.u+p.v>.95f&&p.u+p.v<1.2f)C={.62f,.80f,.88f};break;}case DOOR:{f s=p.u;C={.50f,.30f,.20f};break;}case BLUE:{f s=p.u;C=h2((int)(s*1000),3)>.5f||s>1?V{.24f,.52f,.66f}:V{.34f,.56f,.42f};f b=p.v*9;if(b-floorf(b)<.25f&&ds<50)C=C*.85f;break;}
   case STONE:{f r=P.y/.24f;int ri=floorf(r);f q=(P.x*.8f+P.z*.6f)/.5f+.5f*(ri&1);int qi=floorf(q);f e=min(min(r-ri,1-(r-ri))*.24f,min(q-qi,1-(q-qi))*.5f);C=V{.84f,.78f,.67f}*(.88f+.2f*h2(ri,qi,5));if(e<.022f&&ds<60)C=C*.74f;break;}
   case CAP:C={.97f,.95f,.89f};break;case POLE:C={.30f,.31f,.36f};break;case DOME:{C={.16f,.45f,.72f};f a=atan2f(p.n.z,p.n.x)*14/M_PI,b=p.n.y*9;if((((int)floorf(a)+(int)floorf(b))&1)&&!OV)C=C*1.13f;gl=.5f;break;}case AWN:C={.88f,.20f,.20f};break;case GLASS:C={.20f,.25f,.36f};break;
   case TEX0:case TEX1:case TEX2:case TEX3:{auto&T=TX[p.m-TEX0];int a=cl(p.u)*(TW-1),b=(1-cl(p.v))*(THh-1);unsigned char*q=&T[(b*TW+a)*3];C={q[0]/255.f,q[1]/255.f,q[2]/255.f};break;}}
  f sh=1;{V d=P+n*(OV?8.f:.13f)-sc0;f X=(dot(d,sr)/SR*.5f+.5f)*SN,Y=(dot(d,su)/SR*.5f+.5f)*SN,Z=dot(d,SUN);if(X>2&&Y>2&&X<SN-3&&Y<SN-3){f s=0;for(int a=-1;a<2;a++)for(int b=-1;b<2;b++)s+=SM[((int)Y+a)*SN+(int)X+b]>Z+(OV?14.f:leaf?.25f:.07f)?0:1;sh=s/9;}}
  f nd=dot(n,SUN);if(leaf){f q=ns(P.x*(ds<60?3.2f:1.2f)+P.y,P.z*(ds<60?3.2f:1.2f)+P.y*2.f,6);nd+=(q-.5f)*.75f;sh=.35f+.65f*sh;}
  f li=min(nd*.5f+.5f,.40f+.60f*sh);f tone=.60f+.26f*ss(.46f,.46f+soft*.6f,li)+.16f*ss(.72f,.72f+soft,li);if(leaf&&nd>.92f)tone+=.09f;if(p.m==TER||p.m==ROAD||p.m==PATH||p.m==LINEW)tone=.62f+.40f*ss(.44f,.62f,li);if(p.m==TER&&(ds>500||OV))tone=.58f+.24f*ss(.45f,.60f,li)+.20f*ss(.68f,.86f,li);if(p.m==LINEW&&0)tone=1;
  if(p.m==ORA&&ds<200&&[&]{V g=P*4.f;int a=floorf(g.x),b=floorf(g.y),c=floorf(g.z);f hh=h2(a*7+b*131,c*17+b,8);V o=V{g.x-a-.5f,g.y-b-.5f,g.z-c-.5f};return hh>.72f&&dot(o,o)<.16f;}())C={1.f,.60f,.12f};
  f w=cl((1-tone)*1.7f);C=C*tone*mix({1.02f,1.0f,.97f},{.80f,.90f,1.20f},w);if(gl>0){V hv=norm(SUN-vd);if(dot(n,hv)>.96f)C=mix(C,{1,1,1},.6f);}
  // contorno
  f e=0;for(int dy=-RR;dy<=RR;dy++)for(int dx=-RR;dx<=RR;dx++){if(dx*dx+dy*dy>RR*RR+.5f)continue;int a=x+dx,b=y+dy;if(a<0||b<0||a>=W||b>=Hh)continue;PX&q=PB[b*W+a];if(q.m==GRASS||p.m==GRASS)continue;bool tq=q.m==TER,tp=p.m==TER;f dd=p.z-q.z;f lim=p.z*.035f+.12f;if(tp&&tq){if(dd>p.z*.06f+.8f&&p.m)e=max(e,.40f);}else if(q.id!=p.id&&q.m){if(dd>lim)e=max(e,.85f);else if(dd>=0&&q.m!=LINEW&&p.m!=LINEW&&!(q.m==TER||p.m==TER))e=max(e,.55f);}}
  if(PB[y*W+x].m==0)e=0;if(OV)e*=.55f;else e*=.20f+.80f*expf(-ds/160);C=mix(C,V{.16f,.13f,.16f},e);
  if(p.m==TER&&P.y<1.5f&&ds>3000){C={.36f,.70f,.86f};f g=ns(P.x/900,P.z/160,3);if(g>.6f)C={.46f,.77f,.90f};f k=.45f*cl(ds/30000);C=mix(C,fog,k);}else{f fg=OV?1-expf(-max(0.f,ds-4500)/16000):(1-expf(-max(0.f,ds-30)/7500))*.88f;C=mix(C,fog,fg);}
  o[0]=255*cl(C.x);o[1]=255*cl(C.y);o[2]=255*cl(C.z);o[3]=255;}});for(auto&x:t)x.join();
 FILE*q=fopen(v[4],"wb");fwrite(O.data(),1,O.size(),q);fclose(q);
 if(OV){FILE*q=fopen((string(v[4])+".cam").c_str(),"w");fprintf(q,"%f %f %f %f %f %f %f %f %f %f %f %f %f\n",EYE.x,EYE.y,EYE.z,FW.x,FW.y,FW.z,UP.x,UP.y,UP.z,FOV,RT.x,RT.y,RT.z);fclose(q);q=fopen((string(v[4])+".z").c_str(),"wb");for(auto&p:PB)fwrite(&p.z,4,1,q);fclose(q);}
}

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <thread>
#include <atomic>
#include <string>
using namespace std; typedef float f;
struct V{f x,y,z;};
static inline V operator+(V a,V b){return{a.x+b.x,a.y+b.y,a.z+b.z};} static inline V operator-(V a,V b){return{a.x-b.x,a.y-b.y,a.z-b.z};}
static inline V operator*(V a,f s){return{a.x*s,a.y*s,a.z*s};} static inline V operator*(V a,V b){return{a.x*b.x,a.y*b.y,a.z*b.z};}
static inline f dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;} static inline f len(V a){return sqrtf(dot(a,a));} static inline V norm(V a){return a*(1/len(a));}
static inline V cross(V a,V b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};} static inline V mix(V a,V b,f t){return a+(b-a)*t;}
static inline f cl(f x,f a=0,f b=1){return x<a?a:x>b?b:x;} static inline f ss(f a,f b,f x){f t=cl((x-a)/(b-a));return t*t*(3-2*t);}
static inline f smin(f a,f b,f k){f h=max(k-fabsf(a-b),0.f)/k;return min(a,b)-h*h*k*.25f;} static inline f smax(f a,f b,f k){return -smin(-a,-b,k);}
static inline f ell(V p,V c,V r){p=p-c;V a{p.x/r.x,p.y/r.y,p.z/r.z},b{a.x/r.x,a.y/r.y,a.z/r.z};f k=len(a),m=len(b);return m<1e-6f?-min(r.x,min(r.y,r.z)):k*(k-1)/m;}
static inline f cone(V p,V a,V b,f r1,f r2){V ba=b-a,pa=p-a;f h=cl(dot(pa,ba)/dot(ba,ba));return len(pa-ba*h)-(r1+(r2-r1)*h);}
static inline f seg(V p,V a,V b,f&h){V ba=b-a,pa=p-a;h=dot(pa,ba)/dot(ba,ba);return len(pa-ba*cl(h));}
enum{SKIN=1,JER,GRN,NAVY,HAIR,LENS,HELM,DARK,TIRE,FRAME,SHOE,SOLE,LINE,METAL,GROUND,PALE,LIP,ROSE,SHADE,BLUSH,IRIS,WHITE};
struct H{f d;int m;}; static inline void u(H&h,f d,int m){if(d<h.d){h.d=d;h.m=m;}}
struct St{f head,hand,foot,limb;bool out;}S;
struct Leg{V hip,knee,ank,ped;}L[2]; struct Arm{V sh,el,wr;}A[2]; V HC,P0,P1,P2,P3; V BB{.41f,.27f,0};
void ik(V a,V b,f l1,f l2,int s,V&m){f dx=b.x-a.x,dy=b.y-a.y,d=min(sqrtf(dx*dx+dy*dy),(l1+l2)*.998f);f q=(l1*l1-l2*l2+d*d)/(2*d),h=sqrtf(max(0.f,l1*l1-q*q));f il=1/sqrtf(dx*dx+dy*dy);m={a.x+(dx*q - s*dy*h)*il,a.y+(dy*q + s*dx*h)*il,(a.z+b.z)/2};}
void setup(){
 P0={.235f,1.075f,0};P1={.315f,1.215f,0};P2={.465f,1.345f,0};P3={.585f,1.405f,0};
 HC={.745f+.04f*(S.head-1.2f),1.545f+.12f*(S.head-1.2f),0};
 f an=-1.15f; for(int i=0;i<2;i++){f s=i?-1:1,a=an+i*M_PI;L[i].ped={BB.x+.17f*cosf(a),BB.y+.17f*sinf(a),s*.115f};L[i].hip={.245f,1.045f,s*.09f};
  L[i].ank=L[i].ped+V{-.10f,.135f+(i?.02f:0.f),0};ik(L[i].hip,L[i].ank,.45f,.44f,1,L[i].knee);L[i].knee.z=s*.105f;
  A[i].sh={.595f,1.395f,s*.165f};A[i].wr={.925f,1.025f,s*.205f};ik(A[i].sh,A[i].wr,.29f,.27f,-1,A[i].el);A[i].el.z=s*.245f;}
}
thread_local bool noLens=false; bool GLS=true;
f mapHead(V p,H&h){f hs=S.head;V q=(p-HC)*(1/hs);f c=cosf(.10f),s=sinf(.10f);q={q.x*c-q.y*s,q.x*s+q.y*c,q.z};f az=fabsf(q.z);V m{q.x,q.y,az};
 H k{9,0};
 f sk=ell(q,{-.004f,.004f,0},{.103f,.113f,.090f});
 // mandibula, menton y pomulos
 f fa=smin(sk,ell(q,{.036f,-.050f,0},{.066f,.062f,.066f}),.045f);
 fa=smin(fa,cone(m,{-.008f,-.058f,.064f},{.062f,-.106f,.022f},.021f,.021f),.030f);
 fa=smin(fa,ell(q,{.082f,-.108f,0},{.025f,.021f,.029f}),.022f);
 fa=smin(fa,ell(m,{.062f,-.034f,.050f},{.032f,.020f,.026f}),.022f);
 fa=smin(fa,cone(m,{.088f,.030f,.014f},{.070f,.026f,.060f},.014f,.012f),.020f);
 // cuencas
 fa=smax(fa,-ell(m,{.112f,.000f,.037f},{.026f,.022f,.026f}),.018f);
 // nariz
 f no=cone(q,{.097f,.014f,0},{.123f,-.031f,0},.0080f,.0132f);no=smin(no,ell(m,{.108f,-.037f,.0122f},{.0135f,.0100f,.0095f}),.010f);
 f hol=ell(m,{.114f,-.0462f,.0082f},{.0055f,.0036f,.0040f});fa=smin(fa,no,.013f);
 // boca: sonrisa hundida, labio inferior
 f my=-.0715f+az*az*8.f+q.z*.05f;f mw=az-.037f;
 fa=smin(fa,ell(q,{.093f,-.0830f,0},{.013f,.0075f,.020f}),.012f);
 fa=smin(fa,ell(q,{.099f,-.0640f,0},{.010f,.0065f,.022f}),.012f);
 f gr=max(max(fabsf(q.y-my)-.0026f*(1-.5f*az/.037f),mw),.05f-q.x);
 int fm=SKIN;if(q.x>.05f){if(gr<.0006f)fm=LIP;else if(az<.027f&&q.y<my&&q.y>my-.0125f*(1-az*az/(.027f*.027f)))fm=ROSE;}
 if(hol<.001f)fm=LIP;fa=smax(fa,-(gr+.001f),.004f);
 // hoyuelo
 {f dz=az-.041f,dy=q.y+.058f;if(q.x>.05f&&fabsf(sqrtf(dz*dz+dy*dy)-.011f)<.0011f&&dz>.004f)fm=SHADE;}
 {f dz=(az-.055f)/.017f,dy=(q.y+.036f)/.012f;(void)dz;(void)dy;}
 // oreja
 f er=ell(m,{-.012f,-.018f,.094f},{.0195f,.030f,.012f});f co=ell(m,{-.007f,-.015f,.106f},{.0105f,.018f,.009f});er=smax(er,-co,.006f);if(co<.003f&&er<fa)fm=SHADE;fa=smin(fa,er,.007f);
 u(k,fa,fm);
 // pelo: nuca y patilla
 f hl=max(-q.y-.062f+.35f*max(0.f,q.x+.09f),q.x+.030f);f pat=max(fabsf(q.x-.014f)-.009f,max(-.030f-q.y,q.y-.05f));hl=min(hl,max(q.x-.024f,-.012f-q.y));f top=.052f+.12f*max(0.f,q.x)-q.y;f hair=smax(sk-.0065f,min(min(hl,pat),top),.004f);u(k,hair,HAIR);
 // ojos
 {V ec{.071f,.001f,.0365f};V e=m-ec;f R=.0265f;f r=len(e);f d=r-R;V n=e*(1/r);f zc=(q.z>0?1.f:-1.f)*.04f;V look=norm(V{1,-.02f,.10f});f a1=acosf(cl(dot(n,look),-1,1));
  int em=PALE;if(a1<.17f)em=DARK;else if(a1<.36f)em=IRIS;else if(a1<.41f)em=DARK;V hi=norm(V{1,.20f,.10f+(q.z>0?-.14f:.14f)});if(dot(n,hi)>.9958f)em=WHITE;u(k,d,em);
  f lid=r-R-.0032f;f up=(.0095f-.22f*fabsf(e.z)*fabsf(e.z)/.0265f)-e.y;f lu=smax(lid,up,.002f);u(k,lu,up>-.0030f?DARK:SKIN);f lo=e.y+.0135f;u(k,smax(lid,lo,.002f),SKIN);(void)zc;}
 // cejas
 u(k,min(cone(m,{.1020f,.0365f,.019f},{.0965f,.0405f,.042f},.0050f,.0052f),cone(m,{.0965f,.0405f,.042f},{.076f,.0310f,.066f},.0052f,.0024f)),HAIR);
 // casco
 f he=ell(q,{-.016f,.036f,0},{.139f,.112f,.114f});f cut=(.030f+.19f*q.x)-q.y;he=smax(he,cut*.98f,.012f);he=max(he,-(sk-.004f));int hm=HELM;
 f g=9;for(f z:{.031f,.068f}){g=min(g,ell(m,{.055f,.125f-z*.35f,z},{.062f,.040f,.0115f}));g=min(g,ell(m,{-.105f,.095f-z*.4f,z*.92f},{.075f,.050f,.0115f}));}
 g=min(g,ell(m,{-.03f,.070f,.112f},{.05f,.014f,.025f}));
 f h2=smax(he,-g,.006f);if(g<.006f)hm=DARK;else if(az<.0145f)hm=GRN;else if(cut>-.012f)hm=NAVY;u(k,h2,hm);
 if(GLS){
 f gl=fabsf(ell(q,{.006f,.0f,0},{.128f,.14f,.105f}))-.0028f;f w=max(max(q.y-.027f,-.029f-q.y+(az<.024f?(.024f-az)*1.1f:0.f)+(az>.06f?(az-.06f)*.5f:0.f)),.024f-q.x);gl=smax(gl,w,.006f);
 bool fr=q.y>.0205f;if(!(noLens&&!fr))u(k,gl,fr?DARK:LENS);
 u(k,cone(m,{.030f,.018f,.1025f},{-.03f,.012f,.099f},.005f,.004f),DARK);}
 u(k,cone(m,{.020f,.03f,.095f},{.022f,-.050f,.0905f},.0036f,.0036f),DARK);u(k,cone(m,{.022f,-.050f,.0905f},{.026f,-.084f,.0800f},.0036f,.0036f),DARK);u(k,cone(m,{.026f,-.084f,.0800f},{.036f,-.116f,.052f},.0036f,.0036f),DARK);u(k,cone(m,{.036f,-.116f,.052f},{.046f,-.133f,0},.0036f,.0042f),DARK);
 if(k.d*hs<h.d){h.d=k.d*hs*.55f;h.m=k.m;}
 return 0;}
static f torso(V p){f zz=1/1.38f;V q{p.x,p.y,p.z*zz};f d=cone(q,P0,P1,.102f,.092f);d=smin(d,cone(q,P1,P2,.092f,.112f),.06f);d=smin(d,cone(q,P2,P3,.112f,.088f),.06f);d*=.86f;
 V m{p.x,p.y,fabsf(p.z)};d=smin(d,ell(m,{.185f,1.065f,.062f},{.105f,.095f,.088f}),.05f);d=smin(d,ell(m,A[0].sh+V{-.02f,-.01f,-.02f},{.075f,.07f,.07f}),.07f);return d;}
H map(V p){H h{9,0};
 {f b=len(p-V{.5f,1.25f,0})-.75f; }
 // cabeza
 {f b=len(p-HC)-.2f*S.head;if(b>.06f)u(h,b,0);else mapHead(p,h);}
 // torso
 {f b=len(p-V{.41f,1.25f,0})-.42f;if(b>.06f)u(h,b,0);else{
  f t=torso(p);V sd=norm(P2-P0);f al=dot(p-P1,sd);V bn{-sd.y,sd.x,0};f bk=dot(p-P1,bn);
  u(h,t,NAVY);
  f hem=-.045f-al; f j=smax(t-.007f,hem,.006f);int m=JER;if(al<-.027f)m=GRN;
  if(bk>.02f&&al>-.02f){f pk=.075f;if(fabsf(al-pk)<.0032f&&fabsf(p.z)<.105f)m=LINE;if(al<pk&&(fabsf(fabsf(p.z)-.037f)<.0026f||fabsf(fabsf(p.z)-.104f)<.0026f))m=LINE;}
  u(h,j,m);
  V nb=P3+V{.02f,.035f,0},nt=HC+V{-.03f,-.07f,0}*S.head;f nr=.056f*(.75f+.25f*S.head);
  u(h,cone(p,nb,nt,nr*1.08f,nr),SKIN);V nd=norm(nt-nb);f na=dot(p-nb,nd);f col=max(cone(p,nb-nd*.05f,nb+nd*.1f,nr*1.32f,nr*1.10f),na-.034f);u(h,smin(col,t-.005f,.03f)>t-.0045f?9:col,GRN);
 }}
 for(int i=0;i<2;i++){f sg=i?-1:1;
  {Arm&a=A[i];f b=len(p-(a.sh+a.wr)*.5f)-.40f;if(b>.06f)u(h,b,0);else{f l=S.limb,t;
   f up=cone(p,mix(a.sh,a.el,.35f),a.el,.044f*l,.037f*l);f fo=cone(p,a.el,a.wr,.039f*l,.026f*l);fo=smin(fo,ell(p,mix(a.el,a.wr,.28f),{.052f*l,.052f*l,.043f*l}),.04f);u(h,smin(up,fo,.03f),SKIN);
   seg(p,a.sh,a.el,t);f sl=smax(cone(p,a.sh,a.el,.064f*l,.045f*l),(t-.62f)*.29f,.006f);sl=smin(sl,torso(p)-.007f+.001f,.035f);if(t>.0f){int m=t>.53f?GRN:JER; if(sl<h.d+.0008f&& (t>.02f))u(h,sl,m);}
   f k=S.hand;V c=a.wr+V{.040f,-.008f,0};f ha=ell(p,c,{.050f*k,.032f*k,.034f*k});
   for(int j=0;j<4;j++){V q0=c+V{(-.012f+j*.0165f)*k,.004f*k,sg*.024f*k},q1=q0+V{.008f*k,-.036f*k,sg*.008f*k},q2=q1+V{.004f,-.022f*k,-sg*.016f*k};f fg=min(cone(p,q0,q1,.0125f*k,.0115f*k),cone(p,q1,q2,.0115f*k,.0105f*k));ha=smin(ha,fg,.008f);}
   ha=smin(ha,cone(p,c+V{0,0,-sg*.022f*k},c+V{.045f*k,-.008f*k,-sg*.034f*k},.0135f*k,.0115f*k),.012f);u(h,ha,JER);
   V wd=norm(a.wr-a.el);f wa=dot(p-a.wr,wd);u(h,max(cone(p,a.wr-wd*.03f,a.wr+wd*.03f,.034f*l,.034f*l),max(-.018f-wa,wa-.012f)),GRN);
  }}
  {Leg&a=L[i];V mid=(a.hip+a.ank)*.5f;mid.x+=.08f;f b=len(p-mid)-.56f;if(b>.06f)u(h,b,0);else{f l=S.limb,t,ts;
   f th=cone(p,a.hip,a.knee,.096f*l,.054f*l);f sh=cone(p,a.knee,a.ank,.050f*l,.031f*l);V sd=norm(a.ank-a.knee);V bk=norm(V{-1,0,0}-sd*dot(V{-1,0,0},sd));
   V ca=mix(a.knee,a.ank,.30f)+bk*.022f;f cf=min(9.f,cone(p,ca-sd*.05f,ca+sd*.06f,.050f*l,.040f*l));sh=smin(sh,cf,.05f);f leg=smin(th,sh,.035f);u(h,leg,SKIN);
   seg(p,a.hip,a.knee,t);f so=smax(th-.007f,(t-.66f)*.45f,.006f);so=smin(so,torso(p)+.001f,.05f);V sp=norm(P2-P0);if(dot(p-P1,sp)<-.03f||t>.12f)u(h,so,t>.605f&&so<th?FRAME:NAVY);
   seg(p,a.knee,a.ank,ts);f sk=smax(min(sh,cone(p,a.knee,a.ank,.05f*l,.031f*l))-.005f,(.60f-ts)*.44f,.004f);u(h,sk,ts<.665f&&ts>.63f?GRN:NAVY);
   f k=S.foot;V an=a.ank,he=a.ped+V{-.145f*k-(k-1)*.0f,.050f*k,0},to=a.ped+V{.055f*k,.034f*k,0};V q=p;q.z=a.ped.z+(p.z-a.ped.z)*1.05f;
   f sf=cone(q,he,to,.040f*k,.030f*k);sf=smin(sf,cone(q,an+V{-.005f,-.02f,0},mix(he,to,.45f)+V{0,.012f,0},.040f*k,.036f*k),.04f);
   V fd=norm(to-he),fn{-fd.y,fd.x,0};f hh=dot(p-he,fn);f so1=smax(sf,(-.020f*k)-hh,.008f);V cl0=mix(an,to,.42f);f band=fabsf(dot(p-cl0,norm(to-an)));
   u(h,so1,hh<-.010f*k?SOLE:(band<.008f&&hh>.0f?GRN:SHOE));
   u(h,cone(p,a.ped+V{-.035f,.004f,0},a.ped+V{.035f,.004f,0},.011f,.011f),METAL);
   V cr{a.ped.x,a.ped.y,sg*.062f};u(h,cone(p,{BB.x,BB.y,sg*.055f},cr,.017f,.013f),DARK);u(h,cone(p,cr,a.ped,.009f,.009f),METAL);
  }}
 }
 // ruedas
 for(int w=0;w<2;w++){V c{w?1.0f:0.f,.34f,0};V q=p-c;f r=sqrtf(q.x*q.x+q.y*q.y);f b=max(fabsf(q.z)-.05f,r-.35f);if(b>.05f){u(h,b,0);continue;}
  f ti=sqrtf((r-.324f)*(r-.324f)+q.z*q.z)-.0165f;u(h,ti,TIRE);
  f ri=max(fabsf(r-.283f)-.030f,fabsf(q.z)-(.0125f-.12f*max(0.f,.283f-r)));u(h,ri-.002f,r<.285f&&r>.279f?FRAME:DARK);
  f hb=max(r-.018f,fabsf(q.z)-.045f)-.004f;u(h,hb,METAL);
  if(r<.27f&&r>.015f){f n=10,an=atan2f(q.y,q.x)+.15f,st=2*M_PI/n;an=an-st*floorf(an/st+.5f);f dy=r*sinf(an);f zz=fabsf(q.z)-(.03f*(1-r/.27f));u(h,(sqrtf(dy*dy+zz*zz)-.0028f)*.8f,METAL);}
  u(h,max(fabsf(r-.062f)-.016f,fabsf(q.z+.03f)-.0015f),METAL);
 }
 // cuadro
 {f b=len(p-V{.5f,.62f,0})-.62f;if(b>.06f)u(h,b,0);else{V q{p.x,p.y,p.z*1.45f};f az=fabsf(p.z);V m{p.x,p.y,az};V st{.205f,.93f,0},stj{.262f,.755f,0},ht{.792f,.885f,0},hb{.832f,.765f,0};
  f fr=cone(q,BB,stj,.030f,.026f);fr=smin(fr,cone(q,stj,ht,.024f,.030f),.03f);fr=smin(fr,cone(q,BB,hb,.036f,.036f),.03f);fr=smin(fr,cone(q,ht,hb,.034f,.038f),.03f);
  fr*=.72f;f sy=cone(m,{.275f,.70f,.010f},{.0f,.34f,.058f},.013f,.010f);f cs=cone(m,{BB.x,BB.y,.03f},{.0f,.34f,.058f},.016f,.012f);fr=smin(fr,min(sy,cs),.02f);u(h,fr,FRAME);
  f fk=cone(m,{.838f,.75f,.020f},{.885f,.62f,.048f},.024f,.019f);fk=smin(fk,cone(m,{.885f,.62f,.048f},{1.0f,.34f,.056f},.018f,.010f),.015f);u(h,fk,NAVY);
  u(h,cone(q,stj,st,.021f,.020f)*.72f,NAVY);
  // sillin
  {V s=p-V{.215f,.968f,0};f w=.066f-.05f*ss(-.06f,.09f,s.x);f d=ell(s,{0,0,0},{.142f,.022f,1});d=max(fabsf(s.x)-.135f,max(fabsf(s.y+.10f*s.x*s.x)-.012f,fabsf(s.z)-w))-.008f;u(h,d*.85f,DARK);}
  // manillar
  V sm{.80f,.915f,0},bc{.888f,.930f,0};u(h,cone(p,sm,bc,.021f,.019f),DARK);u(h,cone(m,bc,{.885f,.935f,.19f},.016f,.015f),DARK);V hd{.965f,.955f,.205f};
  u(h,cone(m,{.885f,.935f,.19f},hd,.016f,.019f),DARK);u(h,cone(m,hd,{.992f,1.0f,.205f},.019f,.014f),DARK);u(h,cone(m,{.985f,.975f,.208f},{.985f,.86f,.216f},.009f,.006f),METAL);
  {V c{.925f,.875f,.205f};V k=m-c;f r=sqrtf(k.x*k.x+k.y*k.y);f d=sqrtf((r-.074f)*(r-.074f)+k.z*k.z)-.014f;d=max(d,-(k.x+.0f)*.9f);u(h,d,DARK);u(h,cone(m,{.925f,.801f,.205f},{.855f,.803f,.212f},.014f,.014f),DARK);}
  // transmision
  {V k=p-V{BB.x,BB.y,.05f};f r=sqrtf(k.x*k.x+k.y*k.y);u(h,max(fabsf(r-.085f)-.016f,fabsf(k.z)-.004f),DARK);u(h,max(r-.03f,fabsf(k.z)-.007f),METAL);
   V c=p-V{0,.34f,.045f};f rc=sqrtf(c.x*c.x+c.y*c.y);u(h,max(rc-.045f,fabsf(c.z)-.010f)-.002f,METAL);
   u(h,cone(p,{BB.x-.015f,BB.y+.10f,.05f},{-.01f,.386f,.05f},.0055f,.0055f),DARK);u(h,cone(p,{BB.x,BB.y-.10f,.05f},{.03f,.225f,.05f},.0055f,.0055f),DARK);u(h,cone(p,{.0f,.30f,.06f},{.03f,.225f,.06f},.016f,.013f),DARK);}
  // bidon
  {V a=mix(BB,hb,.30f),b=mix(BB,hb,.62f),o{-.045f*.83f*.9f,.045f,0};o={-.05f,.047f,0};u(h,cone(p,a+o,b+o,.034f,.034f),PALE);V d=norm(b-a);u(h,cone(p,b+o+d*.03f,b+o+d*.052f,.018f,.014f),GRN);}
 }}
 u(h,p.y+.0005f,GROUND);
 return h;}
V nrm(V p){f e=.0009f;V k1{1,-1,-1},k2{-1,-1,1},k3{-1,1,-1},k4{1,1,1};return norm(k1*map(p+k1*e).d+k2*map(p+k2*e).d+k3*map(p+k3*e).d+k4*map(p+k4*e).d);}
V col(int m){switch(m){case SKIN:return{.93f,.68f,.51f};case JER:case HELM:case FRAME:return{.05f,.66f,.89f};case GRN:return{.22f,.85f,.45f};case NAVY:return{.10f,.16f,.29f};case HAIR:return{.28f,.17f,.11f};case LENS:return{.98f,.42f,.20f};case DARK:return{.10f,.12f,.17f};case TIRE:return{.13f,.14f,.18f};case SHOE:return{.95f,.97f,1};case SOLE:return{.16f,.20f,.30f};case LINE:return{.02f,.44f,.66f};case METAL:return{.62f,.68f,.76f};case PALE:return{.93f,.96f,.98f};case LIP:return{.42f,.15f,.14f};case ROSE:return{.86f,.50f,.42f};case SHADE:return{.80f,.52f,.38f};case BLUSH:return{.95f,.62f,.47f};case IRIS:return{.22f,.48f,.62f};case WHITE:return{1.1f,1.1f,1.1f};}return{.5f,.5f,.5f};}
int main(int c,char**v){string st=v[1],vw=v[2];int W=atoi(v[3]),Hh=atoi(v[4]);bool gray=false;if(c>6)GLS=false;
 S=st=="A"?St{1.22f,1.10f,1.06f,1.04f,false}:St{1.62f,1.42f,1.28f,1.0f,true};setup();
 V ta,ro;f fov;if(vw=="side"){ta={.50f,.90f,0};ro={.50f,1.0f,6};fov=.158f;}else if(vw=="back"){ta={.42f,.84f,0};ro={-4.7f,1.9f,.62f};fov=.205f;}else{ta={.53f,.84f,0};ro={4.2f,1.45f,3.3f};fov=.205f;}
 if(vw[0]=='f'&&vw!="front"){ta=HC+V{.0f,-.005f,0};f a=vw[1]=='1'?.10f:vw[1]=='3'?.72f:1.5708f;ro=ta+V{cosf(a)*4,.12f,sinf(a)*4};fov=.052f;}
 if(st=="B")ta.y+=.05f,fov*=1.05f;
 V fw=norm(ta-ro),rt=norm(cross(fw,{0,1,0})),up=cross(rt,fw);vector<f>B(W*Hh*4),N(W*Hh*5);V Ld=norm(V{-.35f,.95f,.75f});if(vw=="front"||vw=="f1"||vw=="f3")Ld=norm(V{.6f,.95f,.55f});if(vw=="back")Ld=norm(V{-.75f,1.1f,.45f});
 atomic<int>ry{0};vector<thread>T;for(int t=0;t<(int)thread::hardware_concurrency();t++)T.emplace_back([&]{int y;while((y=ry++)<Hh)for(int x=0;x<W;x++){f uu=(2*(x+.5f)-W)/Hh*fov,vv=-(2*(y+.5f)-Hh)/(f)Hh*fov;V rd=norm(fw+rt*uu+up*vv);f d=2.5f;H h;bool hit=false;for(int i=0;i<160&&d<12;i++){h=map(ro+rd*d);if(h.d<.0004f){hit=true;break;}d+=h.d*.9f;}
  f*o=&B[(y*W+x)*4],*n=&N[(y*W+x)*5];n[3]=99;n[4]=0;if(!hit)continue;V p=ro+rd*d;f sh=1;{f k=.012f;for(int i=0;i<60&&k<2.2f;i++){H q=map(p+Ld*k);f r=q.d;if(q.m)sh=min(sh,14*r/k);if(sh<.01f)break;k+=cl(r,.008f,.1f);}sh=cl(sh);}
  if(h.m==GROUND){f ao=1;o[3]=cl(.42f*(1-sh)+.30f*(1-cl(ao)));o[0]=.05f;o[1]=.08f;o[2]=.16f;continue;}
  V nn=nrm(p);V thru{0,0,0};bool ln=h.m==LENS;if(ln){noLens=true;f d2=d;H g;bool ok=false;for(int i=0;i<160&&d2<12;i++){g=map(ro+rd*d2);if(g.d<.0004f){ok=true;break;}d2+=g.d*.9f;}if(ok){V p2=ro+rd*d2;V n2=nrm(p2);thru=col(g.m)*(.70f+.30f*ss(.3f,.8f,dot(n2,Ld)*.5f+.5f));}noLens=false;}f ao=1;for(int i=1;i<=5;i++){f e=.022f*i;ao-=max(0.f,e-map(p+nn*e).d)*2.6f/i;}ao=cl(ao,.25f,1);
  f df=dot(nn,Ld)*.5f+.5f;f li=min(df,.32f+.68f*sh);f tone;if(S.out)tone=.60f+.24f*ss(.40f,.44f,li)+.16f*ss(.70f,.74f,li);else tone=.56f+.26f*ss(.30f,.58f,li)+.20f*ss(.58f,.92f,li);tone*=.72f+.28f*ao;bool sk=h.m==SKIN||h.m==ROSE||h.m==SHADE||h.m==BLUSH;if(sk||h.m==PALE&&p.y>1.3f)tone=.30f+.70f*tone;
  V C=gray?V{.72f,.74f,.78f}:col(h.m);if(ln&&!gray)C=mix(C,thru*V{1.0f,.74f,.56f},.70f);V sc{.80f,.86f,1.10f};if(sk)sc={1.02f,.88f,.86f};f w=cl((1-tone)*1.5f);C=C*tone*mix({1,1,1},sc,w);
  f fr=powf(1-cl(-dot(nn,rd)),3.f)*(nn.y*.5f+.5f);C=C+V{.55f,.75f,.95f}*(fr*(S.out?.10f:.22f));
  if(!gray){V hv=norm(Ld-rd);f sp=powf(cl(dot(nn,hv)),h.m==LENS?60.f:40.f);f ks=(h.m==LENS)?.7f:(h.m==HELM||h.m==FRAME)?.35f:(h.m==SHOE||h.m==PALE)?.1f:(h.m==DARK||h.m==METAL||h.m==TIRE)?.18f:.03f;if(S.out)sp=ss(.45f,.55f,sp);C=C+V{1,1,1}*(sp*ks*sh);}
  o[0]=C.x;o[1]=C.y;o[2]=C.z;o[3]=1;n[0]=nn.x;n[1]=nn.y;n[2]=nn.z;n[3]=d;n[4]=h.m;}});for(auto&t:T)t.join();
 vector<unsigned char>O(W*Hh*4);int R=S.out?max(1,W/620):0;for(int y=0;y<Hh;y++)for(int x=0;x<W;x++){int i=y*W+x;f e=0;if(R)for(int dy=-R;dy<=R;dy++)for(int dx=-R;dx<=R;dx++){if(dx*dx+dy*dy>R*R)continue;int a=x+dx,b=y+dy;if(a<0||b<0||a>=W||b>=Hh)continue;int j=b*W+a;if(N[j*5+4]==0)continue;f dd=N[i*5+3]-N[j*5+3];if(dd>.035f){f th=1;e=max(e,th);}else if(N[i*5+4]!=N[j*5+4]&&N[j*5+4]!=LINE&&N[i*5+4]!=LINE&&dx*dx+dy*dy<=R*R/3)e=max(e,.75f);}
  f al=max(B[i*4+3],e);V k{.03f,.06f,.12f};for(int q=0;q<3;q++){f cc=B[i*4+q];f b0=q==0?k.x:q==1?k.y:k.z;O[i*4+q]=(unsigned char)(255*cl(cc*(1-e)+b0*e));}O[i*4+3]=(unsigned char)(255*al);}
 FILE*fo=fopen(v[5],"wb");fwrite(O.data(),1,O.size(),fo);fclose(fo);}

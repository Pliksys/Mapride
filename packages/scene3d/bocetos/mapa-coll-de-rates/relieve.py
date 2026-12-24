import math,urllib.request,io,re,sys
import numpy as np
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from PIL import Image
s=open(Path(__file__).resolve().parents[4]/'apps/mobile/assets/routes/coll-de-rates-parcent.gpx').read()
P=[(float(a),float(b),float(e)) for a,b,e in re.findall(r'<trkpt lat="([-\d.]+)" lon="([-\d.]+)"[^>]*>\s*<ele>([-\d.]+)',s)]
la0,lo0=38.7335,-0.0660
kx=111320*math.cos(math.radians(la0));ky=110574
def px(la,lo,z):
    n=2**z*256;return (lo+180)/360*n,(1-math.asinh(math.tan(math.radians(la)))/math.pi)/2*n
def grid(z,half,step,out):
    n=int(2*half/step)+1;xs=np.linspace(-half,half,n)
    x0,_=px(la0,lo0-half/kx,z);x1,_=px(la0,lo0+half/kx,z);_,y0=px(la0+half/ky,lo0,z);_,y1=px(la0-half/ky,lo0,z)
    tx=range(int(x0//256),int(x1//256)+1);ty=range(int(y0//256),int(y1//256)+1)
    def g(t):
        for k in range(4):
            try:
                return t,np.array(Image.open(io.BytesIO(urllib.request.urlopen(f'https://s3.amazonaws.com/elevation-tiles-prod/terrarium/{z}/{t[0]}/{t[1]}.png',timeout=20).read())).convert('RGB')).astype(np.float32)
            except Exception as e: err=e
        raise err
    M=np.zeros((len(ty)*256,len(tx)*256),np.float32)
    with ThreadPoolExecutor(12) as ex:
        for t,a in ex.map(g,[(x,y) for x in tx for y in ty]):
            M[(t[1]-ty[0])*256:(t[1]-ty[0]+1)*256,(t[0]-tx[0])*256:(t[0]-tx[0]+1)*256]=a[...,0]*256+a[...,1]+a[...,2]/256-32768
    # z = sur
    lon=lo0+xs/kx;lat=la0-xs/ky;nn=2**z*256
    X=(lon+180)/360*nn-tx[0]*256-.5;Y=(1-np.arcsinh(np.tan(np.radians(lat)))/math.pi)/2*nn-ty[0]*256-.5
    xi=np.clip(X.astype(int),0,M.shape[1]-2);yi=np.clip(Y.astype(int),0,M.shape[0]-2);fx=(X-xi)[None];fy=(Y-yi)[:,None]
    G=M[np.ix_(yi,xi)]*(1-fx)*(1-fy)+M[np.ix_(yi,xi+1)]*fx*(1-fy)+M[np.ix_(yi+1,xi)]*(1-fx)*fy+M[np.ix_(yi+1,xi+1)]*fx*fy
    G.astype(np.float32).tofile(out);print(out,n,G.min(),G.max(),len(tx)*len(ty));return G
A=grid(14,5000,8,'near.f32');B=grid(11,32000,64,'far.f32')
# Las teselas sin datos del relieve fino se rellenan con el relieve lejano
b=np.argwhere(A<-100);y=(b[:,0]*8+27000)/64;x=(b[:,1]*8+27000)/64;i=y.astype(int);j=x.astype(int);u=x-j;v=y-i
A[b[:,0],b[:,1]]=(B[i,j]*(1-u)+B[i,j+1]*u)*(1-v)+(B[i+1,j]*(1-u)+B[i+1,j+1]*u)*v
A.astype(np.float32).tofile('near.f32')
R=np.array([((o-lo0)*kx,(la0-a)*ky,e) for a,o,e in P])
d=np.r_[0,np.cumsum(np.hypot(*np.diff(R[:,:2],axis=0).T))];t=np.arange(0,d[-1],2.)
Q=np.stack([np.interp(t,d,R[:,k]) for k in range(3)],1)
def gs(v,s):
    k=np.arange(-int(4*s),int(4*s)+1);w=np.exp(-k*k/2/s/s);w/=w.sum();e=len(k)//2
    # extremos por reflexion impar
    p=np.r_[2*v[0]-v[e:0:-1],v,2*v[-1]-v[-2:-e-2:-1]];return np.convolve(p,w,'valid')
Q[:,0]=gs(Q[:,0],4);Q[:,1]=gs(Q[:,1],4);Q[:,2]=gs(Q[:,2],30)
Q.astype(np.float32).tofile('road.f32');print(len(Q),Q[0],Q[-1])
i=((Q[:,:2]+5000)/8);dm=A[i[:,1].round().astype(int),i[:,0].round().astype(int)];print('dif carretera-DEM',np.percentile(Q[:,2]-dm,[0,10,50,90,100]))

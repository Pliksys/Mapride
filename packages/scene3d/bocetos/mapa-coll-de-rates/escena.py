import subprocess,random,sys
import numpy as np
from PIL import Image,ImageDraw,ImageFilter
def sky(W,H,hz,seed):
    random.seed(seed);w,h=W//2,H//2;hh=h*hz;y=np.clip(np.arange(h)/hh,0,1)[:,None];a=np.array([70,158,222.]);b=np.array([158,212,238.]);c=np.array([222,240,244.])
    g=np.where(y<.6,a+(b-a)*(y/.6),b+(c-b)*((y-.6)/.4));im=Image.fromarray(np.repeat(g[:,None,:],w,1).astype('uint8'))
    def cl(cx,cy,s,n=22):
        l=Image.new('L',(w,h),0);d=ImageDraw.Draw(l);l2=Image.new('L',(w,h),0);d2=ImageDraw.Draw(l2)
        for k in range(n):
            u=random.uniform(-1,1);r=s*w*(.07+.13*(1-abs(u)))*random.uniform(.7,1.1);x=w*cx+u*s*w*.62;yy=h*cy-random.uniform(0,1)*(1-abs(u))*s*w*.22
            d.ellipse([x-r,yy-r*.75,x+r,yy+r*.6],fill=255);d2.ellipse([x-r*.95,yy-r*.75,x+r*.85,yy+r*.22],fill=255)
        l=l.filter(ImageFilter.GaussianBlur(w/500));l2=l2.filter(ImageFilter.GaussianBlur(w/260))
        im.paste((206,226,240),(0,0),l);im.paste((255,254,250),(0,0),Image.fromarray(np.minimum(np.array(l),np.array(l2))))
    cl(random.uniform(.12,.3),hz*.62,.34);cl(random.uniform(.66,.9),hz*.42,.42);cl(random.uniform(.42,.58),hz*.86,.2)
    return im.resize((W,H),Image.BICUBIC)
def scene(n,w,h,hz,seed,ex=0,an=2.0,rider=True,ss=2,args=()):
    W,H=w*ss,h*ss;subprocess.run(['./mapa',n,str(W),str(H),n+'.raw',*map(str,args)],check=True)
    b=sky(W,H,hz,seed);im=Image.frombytes('RGBA',(W,H),open(n+'.raw','rb').read());b.paste(im,(0,0),im)
    return b.resize((w,h),Image.LANCZOS)

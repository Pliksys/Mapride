import numpy as np,sys
from PIL import Image,ImageDraw,ImageFont
from escena import scene
F=lambda s,b=True:ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans%s.ttf'%('-Bold' if b else ''),s)
Q=np.fromfile('road.f32',np.float32).reshape(-1,3);D=np.arange(len(Q))*2/1000
gr=np.array([(Q[min(len(Q)-1,i+50),2]-Q[max(0,i-50),2])/((min(len(Q)-1,i+50)-max(0,i-50))*2)*100 for i in range(len(Q))])
col=lambda g:(86,190,98) if g<4 else (246,204,60) if g<7 else (244,140,48) if g<9 else (222,60,56)
Z=[(0,.35,'1','El pueblo'),(.35,1.6,'2','Los bancales'),(1.6,3.5,'3','Las curvas'),(3.5,6.0,'4','La cornisa'),(6.0,D[-1],'5','El alto')]
INK=(14,34,58);P=30;W=1850;w1=W-2*P;w2=(W-3*P)//2
def lab(b,t,s=28):
    d=ImageDraw.Draw(b);f=F(s);w=d.textlength(t,font=f);d.rounded_rectangle([18,18,54+w,18+s+22],14,fill=INK);d.text((36,26),t,font=f,fill='white')
def ov(h):
    im=scene('ov',w1,h,.3,7,rider=False);c=np.fromfile('ov.raw.cam',sep=' ');E,FW,UP,fv,RT=c[:3],c[3:6],c[6:9],c[9],c[10:13]
    zb=np.fromfile('ov.raw.z',np.float32).reshape(h*2,w1*2)
    def pj(p):
        d=np.array(p)-E;z=d@FW;return ((d@RT)/z/fv*h+w1)/2,(1-(d@UP)/z/fv)/2*h,z
    S=2;big=im.resize((w1*S,h*S),Image.BICUBIC);d=ImageDraw.Draw(big);pts=[pj((q[0],q[2]*1.45+14,q[1])) for q in Q[::4]]
    print('ocultos',sum(1 for x,y,z in pts if zb[min(h*2-1,max(0,int(y*2))),min(w1*2-1,max(0,int(x*2)))]<z-60),len(pts))
    for wd,cc in((17,INK),(12,'white'),(8,None)):
        for i in range(len(pts)-1):
            a,b=pts[i],pts[i+1];k=cc or col(gr[i*4]);d.line([(a[0]*S,a[1]*S),(b[0]*S,b[1]*S)],fill=k,width=wd*S//(1));r=wd*S/2;d.ellipse([a[0]*S-r,a[1]*S-r,a[0]*S+r,a[1]*S+r],fill=k)
    im=big.resize((w1,h),Image.LANCZOS);d=ImageDraw.Draw(im)
    for (a,b,n,t),(ox,oy) in zip(Z,((130,60),(-250,30),(200,60),(190,-140),(-170,-130))):
        q=Q[int((a+b)/2*500)] if n not in '15' else Q[60 if n=='1' else -1];x,y,_=pj((q[0],q[2]*1.45+14,q[1]));f=F(27);s=n+'  '+t;tw=d.textlength(s,font=f);X,Y=x+ox,y+oy
        d.line([(x,y),(X,Y)],fill=INK,width=4);d.ellipse([x-8,y-8,x+8,y+8],fill='white',outline=INK,width=4);d.rounded_rectangle([X-tw/2-18,Y-24,X+tw/2+18,Y+24],14,fill='white',outline=INK,width=3);d.text((X-tw/2,Y-17),s,font=f,fill=INK)
    lab(im,'El recorrido completo, desde el aire');return im
def prof(h):
    S=2;im=Image.new('RGB',(w1*S,h*S),'white');d=ImageDraw.Draw(im);x0,x1,y0,y1=90,w1-40,118,h-52;X=lambda k:(x0+(x1-x0)*k/D[-1])*S;Y=lambda e:(y1-(y1-y0)*(e-240)/(640-240))*S
    for i in range(0,len(Q)-5,5):d.polygon([(X(D[i]),Y(Q[i,2])),(X(D[i+5])+1,Y(Q[i+5,2])),(X(D[i+5])+1,y1*S),(X(D[i]),y1*S)],fill=col(gr[i+2]))
    d.line([(X(D[i]),Y(Q[i,2])) for i in range(0,len(Q),5)],fill=INK,width=5*S)
    for a,b,n,t in Z:
        if a:
            for yy in range(int(y0*S),int(y1*S),16):d.line([(X(a),yy),(X(a),yy+8)],fill=(120,134,150),width=2)
    for a,b,n,t in Z:
        s=n+'  '+t;f=F(21*S);tw=d.textlength(s,font=f);m=(X(a)+X(b))/2
        if n=='1':m=X(0)+tw/2-10
        if n=='5':m=X(D[-1])-tw/2+10
        yy=80*S
        d.text((m-tw/2,yy),s,font=f,fill=INK)
    f=F(18*S,False)
    for k in range(0,7):d.text((X(k)-d.textlength(str(k),font=f)/2,(y1+8)*S),str(k),font=f,fill=(80,96,116))
    d.text((X(D[-1])-d.textlength('km',font=f),(y1+8)*S),'km',font=f,fill=(80,96,116))
    for e in(300,400,500,600):d.text((14*S,Y(e)-11*S),'%d m'%e,font=f,fill=(80,96,116))
    lx=0
    for g,t in((2,'menos de 4 %'),(5,'4 a 7 %'),(8,'7 a 9 %'),(10,'más de 9 %')):
        d.rounded_rectangle([(700+lx)*S,20*S,(724+lx)*S,42*S],6,fill=col(g));d.text(((732+lx)*S,18*S),t,font=f,fill=INK);lx+=58+d.textlength(t,font=f)/S
    im=im.resize((w1,h),Image.LANCZOS);lab(im,'El perfil de la ruta',26);return im
def main():
    H1,H2,H3,H4=1000,360,620,900;B=Image.new('RGB',(W,P*6+H1+H2+2*H3+H4),(240,245,250));y=P
    B.paste(ov(H1),(P,y));y+=H1+P;B.paste(prof(H2),(P,y));y+=H2+P
    for row in((('pueblo',.5,11,1,2.0,'1  El pueblo'),('bancal',.45,5,0,-1.2,'2  Los bancales')),(('curva',.4,6,2,.3,'3  Las curvas'),('cornisa',.5,7,0,2.2,'4  La cornisa'))):
        for i,(n,hz,sd,ex,an,t) in enumerate(row):
            im=scene(n,w2,H3,hz,sd,rider=False);lab(im,t);B.paste(im,(P+i*(w2+P),y))
        y+=H3+P
    im=scene('alto',w1,H4,.5,8,rider=False);lab(im,'5  El alto');B.paste(im,(P,y));B.save('boceto.png')
if __name__=='__main__':main()

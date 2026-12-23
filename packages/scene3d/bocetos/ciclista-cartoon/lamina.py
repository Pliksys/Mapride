import subprocess
from PIL import Image,ImageDraw,ImageFont
SS=2;CW,PH,RH=880,820,760;P=30
F=lambda n,b=True:ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans%s.ttf'%('-Bold' if b else ''),n)
def bg(w,h,hz):
    im=Image.new('RGB',(w,h));d=ImageDraw.Draw(im)
    for y in range(h):
        t=min(1,y/(h*hz));d.line([(0,y),(w,y)],fill=tuple(int(a+(b-a)*t) for a,b in zip((120,196,240),(226,242,250))))
    H=int(h*hz)
    def hill(pts,c): d.polygon([(0,h)]+[(int(x*w),int(H-y*h)) for x,y in pts]+[(w,h)],fill=c)
    hill([(0,.16),(.12,.26),(.2,.22),(.34,.36),(.44,.27),(.55,.31),(.7,.18),(.84,.29),(1,.2)],(158,190,214))
    hill([(0,.07),(.15,.15),(.3,.09),(.5,.17),(.68,.08),(.85,.15),(1,.1)],(126,178,140))
    hill([(0,.02),(.25,.05),(.5,.02),(.75,.05),(1,.03)],(104,163,106))
    for x,s in((.05,.9),(.13,.6),(.88,.75),(.95,1.0)):
        cx,by=int(x*w),H+int(.005*h);r=int(s*h*.05);d.rectangle([cx-r//7,by-r,cx+r//7,by],fill=(112,82,62))
        d.ellipse([cx-r,by-int(2.3*r),cx+r,by-int(.8*r)],fill=(52,122,82));d.ellipse([cx-int(.6*r),by-int(2.8*r),cx+int(.7*r),by-int(1.6*r)],fill=(72,146,96))
    rd=int(H+.035*h);d.rectangle([0,rd,w,h],fill=(122,130,146));d.rectangle([0,rd,w,rd+h//110],fill=(240,244,248))
    return im
W=P*3+CW*2;board=Image.new('RGB',(W,120+PH+2*RH+P*4),(245,248,251));d=ImageDraw.Draw(board)
for c,(s,t) in enumerate((('A','A · Suave'),('B','B · Marcada'))):
    X=P+c*(CW+P);d.text((X,22),t,font=F(44),fill=(14,34,58));d.text((X,78),('Casi humano, colores limpios' if s=='A' else 'Cabeza y manos grandes, contorno fino'),font=F(25,False),fill=(84,104,128))
    y=130
    for v,h,hz in(('side',PH,.80),('back',RH,.52),('front',RH,.52)):
        subprocess.run(['./ciclista',s,v,str(CW*SS),str(h*SS),'t.raw'],check=True)
        im=Image.frombytes('RGBA',(CW*SS,h*SS),open('t.raw','rb').read());b=bg(CW*SS,h*SS,hz);b.paste(im,(0,0),im)
        board.paste(b.resize((CW,h),Image.LANCZOS),(X,y));y+=h+P
board.save('boceto.png')

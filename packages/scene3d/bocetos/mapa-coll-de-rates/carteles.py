from PIL import Image,ImageDraw,ImageFont
F=lambda s:ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',s)
def sg(n,bg,fg,ls,bd=None):
    im=Image.new('RGB',(1024,512),bg);d=ImageDraw.Draw(im)
    if bd:d.rounded_rectangle([22,22,1002,490],30,outline=bd,width=14)
    for t,s,y in ls:
        w=d.textlength(t,font=F(s));d.text(((1024-w)/2,y),t,font=F(s),fill=fg)
    open(f'tex{n}.raw','wb').write(im.tobytes())
sg(0,(250,250,246),(22,38,70),[('COLL DE RATES',98,70),('a 5,4 km',120,190),('media 6 %',92,350)],(22,38,70))
sg(1,(250,250,246),(22,38,70),[('COLL DE RATES',98,70),('a 1,4 km',120,190),('media 5 %',92,350)],(22,38,70))
im=Image.new('RGB',(1024,176),(226,52,52));d=ImageDraw.Draw(im);w=d.textlength('COLL DE RATES',font=F(92));d.text(((1024-w)/2,34),'COLL DE RATES',font=F(92),fill='white');open('tex2.raw','wb').write(im.resize((1024,512),Image.LANCZOS).tobytes())
sg(3,(110,62,34),(255,255,255),[('COLL',150,70),('DE RATES',150,255)],(255,255,255))

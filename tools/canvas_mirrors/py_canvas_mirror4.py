#!/usr/bin/env python3
"""P3-T5 genuine-title two-source mirror v2 / REV2 fan-synced (post-ring compositor). Independently
composites the title frame from the decoded Title_eng pair with the SAME
integer/f32 laws as gx_title_driver.cpp compose_genuine_frame (base13 copy,
base3 src-alpha, additive rings f32-rotate/double-affine, logo halves,
record10 wave), writes /tmp/py_canvas.raw + prints fnv1a64."""
import struct, math, sys, re, os
# P3-MIRROR-LAND-1 (2026-12-20): landed from the lane archive with the absolute root
# replaced by a repo-relative resolve (env PSO_METAL_ROOT wins). Supply it reads stays
# gitignored local_assets + /tmp driver dumps; see tools/canvas_mirrors/README.md.
R = (os.environ.get("PSO_METAL_ROOT") or
     os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))) + "/"
def f32(x): return struct.unpack('f', struct.pack('f', x))[0]
def fnv(b):
    h = 0xCBF29CE484222325
    for c in b: h = ((h ^ c) * 0x100000001B3) % (1 << 64)
    return h

PI = f32(3.14159203)
SIN = [0.0] * 65536; COS = [0.0] * 65536
for i in range(65536):
    j = 2 * i
    ang = f32(f32(PI * f32(j)) / 65536.0)
    SIN[i] = f32(math.sin(ang)); COS[i] = f32(math.cos(ang))
def gt_sin(a): return SIN[a & 0xFFFF]
def gt_cos(a): return COS[a & 0xFFFF]
def color0(fr):
    m = (fr % 120) * 3
    ang = f32(f32(f32(65536.0/360.0) * f32(m)))
    wave = f32(1.0 + gt_sin(int(ang) & 0xFFFF))
    return int(f32(f32(255.0) * f32(wave/2.0)))

def rgb565(v): return ((v>>11)*255//31, ((v>>5)&0x3F)*255//63, (v&0x1F)*255//31)
def cblock(px, key3):
    c0=(px[0]<<8)|px[1]; c1=(px[2]<<8)|px[3]
    r0,g0,b0=rgb565(c0); r1,g1,b1=rgb565(c1)
    if c0>c1:
        pal=[(r0,g0,b0,255),(r1,g1,b1,255),
             ((2*r0+r1)//3,(2*g0+g1)//3,(2*b0+b1)//3,255),
             ((r0+2*r1)//3,(g0+2*g1)//3,(b0+2*b1)//3,255)]
    else:
        a3 = 0 if key3 else 255
        pal=[(r0,g0,b0,255),(r1,g1,b1,255),((r0+r1)//2,(g0+g1)//2,(b0+b1)//2,255),(0,0,0,a3)]
    o=[]
    for yy in range(4):
        bs=px[4+yy]
        for xx in range(4): o.append(pal[(bs>>(6-2*xx))&3])
    return o
def rgb5a3(v):
    if v & 0x8000: return (((v>>10)&0x1F)*255//31,((v>>5)&0x1F)*255//31,(v&0x1F)*255//31,255)
    a=(v>>12)&7
    return (((v>>8)&0xF)*17,((v>>4)&0xF)*17,(v&0xF)*17,a*255//7)

dec=open(R+"host/bringup/local_assets/Title_eng.gvm","rb").read()
hdr=struct.unpack_from("<I",dec,4)[0]; count=struct.unpack_from(">H",dec,10)[0]
tex=[]; off=hdr+8
for k in range(count):
    sz=struct.unpack_from("<I",dec,off+4)[0]
    fmtw=struct.unpack_from(">I",dec,off+8)[0]
    w=struct.unpack_from(">H",dec,off+12)[0]; h=struct.unpack_from(">H",dec,off+14)[0]
    pay=dec[off+16:off+16+sz-8]
    img=[[(0,0,0,255)]*w for _ in range(h)]
    if (fmtw & 0xFF)==0x0E:
        key3 = (fmtw==0x80E)
        for ty in range(h//8):
            for tx in range(w//8):
                for b in range(4):
                    o=(ty*(w//8)+tx)*32+b*8
                    blk=cblock(pay[o:o+8], key3)
                    for i2 in range(16):
                        img[ty*8+(b>>1)*4+(i2>>2)][tx*8+(b&1)*4+(i2&3)]=blk[i2]
    elif fmtw==0x805:
        for y in range(h):
            for x in range(w):
                o=((y>>2)*(w>>2)+(x>>2))*32+((y&3)*4+(x&3))*2
                img[y][x]=rgb5a3((pay[o]<<8)|pay[o+1])
    else: sys.exit(f"unsupported fmt {fmtw:03X}")
    tex.append((w,h,img)); off+=sz+8
assert off==len(dec),(off,len(dec))

tiles=[tuple(int(x,0) for x in m) for m in
       re.findall(r'\{ (0x[0-9A-Fa-f]+), (0x[0-9A-Fa-f]+), (0x[0-9A-Fa-f]+), (0x[0-9A-Fa-f]+), (\d+) \}',
       open(R+"host/gx/dl/gx_title_dl.h").read().split("gx_title_bg_tiles[8] = {")[1].split("};")[0])]

can=[[(0,0,0,255) for _ in range(640)] for _ in range(480)]

from math import floor
def blin(img,w,h,un,vn):
    s=un*float(w)-0.5; r=vn*float(h)-0.5
    x0=int(floor(s)); y0=int(floor(r))
    fx=0 if (float(x0+1)-s)>=1.0 else int((s-float(x0))*256.0+0.5)
    fx=max(0,min(256,fx))
    fy=0 if (float(y0+1)-r)>=1.0 else int((r-float(y0))*256.0+0.5)
    fy=max(0,min(256,fy))
    xa=max(0,min(w-1,x0)); xb=max(0,min(w-1,x0+1)); ya=max(0,min(h-1,y0)); yb=max(0,min(h-1,y0+1))
    out=[]
    for c in range(4):
        a00=img[ya][xa][c]; a01=img[ya][xb][c]; a10=img[yb][xa][c]; a11=img[yb][xb][c]
        top=(a00*(256-fx)+a01*fx+128)>>8
        bot=(a10*(256-fx)+a11*fx+128)>>8
        out.append((top*(256-fy)+bot*fy+128)>>8)
    return tuple(out)

def layer_tiles(base, mode):
    for (x0,y0,tw,th,tid) in tiles:
        w,h,img=tex[base+tid]
        for py in range(th):
            sy=y0+py
            if sy>=480: break
            for px in range(tw):
                sx=x0+px
                if sx>=640: break
                p=blin(img,w,h,(float(px)+0.5)/float(tw),(float(py)+0.5)/float(th)); d=can[sy][sx]
                if mode==1: can[sy][sx]=(min(255,d[0]+p[0]),min(255,d[1]+p[1]),min(255,d[2]+p[2]),255)
                elif mode==2:
                    a=p[3]; can[sy][sx]=((p[0]*a+d[0]*(255-a)+127)//255,(p[1]*a+d[1]*(255-a)+127)//255,(p[2]*a+d[2]*(255-a)+127)//255,255)
                else: can[sy][sx]=(p[0],p[1],p[2],255)

def rotate_quad(c0,c1,angle,radius):
    sr=f32(f32(radius)*gt_sin(angle)); cr=f32(f32(radius)*gt_cos(angle))
    q=[0.0]*7
    q[0]=f32(f32(0.5*f32(sr-cr))+c0); q[1]=-f32(f32(0.5*f32(sr+cr))-c1)
    q[3]=cr; q[4]=sr; q[5]=-sr; q[6]=cr
    return q
def ring_quad(t,u0,v0,uw,vh,cx,cy,angle,radius,tint):
    if t>=len(tex): return
    w,h,img=tex[t]
    q=rotate_quad(cx,cy,angle,radius)
    qx,qy,qbx,qby,qcx,qcy=[float(x) for x in (q[0],q[1],q[3],q[4],q[5],q[6])]
    det=f32(f32(q[3]*q[6])-f32(q[4]*q[5]))
    if det==0: return
    minx,maxx,miny,maxy=qx,qx,qy,qy
    for ex,ey in ((qbx,qby),(qcx,qcy),(qbx+qcx,qby+qcy)):
        minx=min(minx,qx+ex); maxx=max(maxx,qx+ex); miny=min(miny,qy+ey); maxy=max(maxy,qy+ey)
    tr,tg,tb=(tint>>16)&0xFF,(tint>>8)&0xFF,tint&0xFF
    ix0=max(0,int(minx)); ix1=min(639,int(maxx)+1); iy0=max(0,int(miny)); iy1=min(479,int(maxy)+1)
    for sy in range(iy0,iy1+1):
        py=479.0-sy
        for sx in range(ix0,ix1+1):
            dx=float(sx)-qx; dy=py-qy
            u=(dx*qcy-dy*qcx)/det; v=(qbx*dy-qby*dx)/det
            if u<0 or u>1 or v<0 or v>1: continue
            p=blin(img,w,h,float(u0)+u*float(uw),float(v0)+v*float(vh)); d=can[sy][sx]
            a=p[0]*tr//255; b2=p[1]*tg//255; c2=p[2]*tb//255
            can[sy][sx]=(min(255,d[0]+a),min(255,d[1]+b2),min(255,d[2]+c2),255)
def layer_rings(f):
    ph=f%300
    if ph<150 or ph>180:
        tint=(0<<16)|(0x58<<8)|0x73
    else:
        tt=f32((ph-150)/15.0) if ph<165 else f32((180-ph)/15.0)
        # driver law (fma contraction): int(f32((255-c)*t + c)), product exact in f64
        r=int(f32((255-0)*tt + 0.0)); g=int(f32((255-0x58)*tt + 88.0)); b=int(f32((255-0x73)*tt + 115.0))
        tint=(r<<16)|(g<<8)|b
    angle=int((f<<16)//900)
    ring_quad(11,0.0,0.0,f32(0.83984375),f32(0.83984375),f32(320.0),f32(220.0),(-angle)&0xFFFF,f32(430.0),tint)
    ring_quad(12,0.0,0.0,f32(0.34765625),f32(0.34765625),f32(320.0),f32(220.0),angle&0xFFFF,f32(178.0),tint)
    rof=((-137.0,-79.0),(137.0,-79.0),(0.0,156.0))
    sa=gt_sin(angle); ca=gt_cos(angle)
    for ox,oy in rof:
        # era: px=fmadds(off1,sa, fnmsubs(off0,ca,320)); py=fmadds(off1,ca, fmadds(off0,sin,220))
        px=f32(f32(320.0 - ox*ca) + oy*sa)
        py=f32(f32(220.0 + ox*sa) + oy*ca)
        ring_quad(12,f32(0.349609375),0.0,f32(0.203125),f32(0.203125),px,py,(-2*angle)&0xFFFF,f32(104.0),tint)


def layer_pulse(f):
    n=f%300
    if n<150 or n>170: return
    t=(n-150)/20.0
    c=int(f32(255.0*f32(1.0-t)))
    half=0.5*(128.0*(4.2*t))
    w,h,img=tex[12]
    ix0=max(0,int(320-half)); ix1=min(639,int(320+half))
    for sy in range(max(0,479-int(200+half)),min(479,479-int(200-half))+1):
        py=479.0-sy
        for sx in range(ix0,ix1+1):
            u=(sx-(320.0-half))/(2.0*half); v=(py-(200.0-half))/(2.0*half)
            if u<0 or u>1 or v<0 or v>1: continue
            p=blin(img,w,h,0.57421875+u*(0.82421875-0.57421875),v*0.25); d=can[sy][sx]
            can[sy][sx]=(min(255,d[0]+p[0]*c//255),min(255,d[1]+p[1]*c//255),min(255,d[2]+p[2]*c//255),255)

def logo_halves():
    for tq,lx in ((1,64),(2,320)):
        if tq>=len(tex): continue
        w,h,img=tex[tq]
        for sy in range(61,317):
            for sx in range(lx,lx+256):
                p=img[sy-61][sx-lx]; d=can[sy][sx]; a=p[3]
                can[sy][sx]=((p[0]*a+d[0]*(255-a)+127)//255,(p[1]*a+d[1]*(255-a)+127)//255,(p[2]*a+d[2]*(255-a)+127)//255,255)
def record10(AA):
    w,h,img=tex[0]; x0,y0,qw,qh=193,338,256,32
    u0,u1=0.0,255/256.0; v0,v1=0.0,31/256.0
    for py in range(qh):
        sy=y0+py
        if sy<0 or sy>=480: continue
        for px in range(qw):
            sx=x0+px
            if sx<0 or sx>=640: continue
            u=u0+(u1-u0)*((px+0.5)/qw); v=v0+(v1-v0)*((py+0.5)/qh)
            p=blin(img,w,h,u,v); d=can[sy][sx]; sa=p[3]*AA
            can[sy][sx]=((p[0]*sa+d[0]*(65025-sa)+32512)//65025,(p[1]*sa+d[1]*(65025-sa)+32512)//65025,(p[2]*sa+d[2]*(65025-sa)+32512)//65025,255)

# ---- CARD-2 fan (python two-source of gx_title_driver CARD-2 block) ----
_fx5=open("/tmp/gfx_5.raw","rb").read(); _fx43=open("/tmp/gfx_43.raw","rb").read()
def fan(f):
    n=[17,8]; L=34; AX=[164.0,96.0]; AY=6.0; W=[112.0,20.8]; FMAX=255; KF=9; FF=48
    FE=(8,6); FO=(19,7); nxt=1
    def rnd():
        nonlocal nxt
        nxt=(nxt*1103515245+12345)&0xFFFFFFFF
        return ((nxt>>16)&0x7FFF)/32768.0
    for tick in range(f+1):
        for em in (0,1):
            for _ in range(n[em]):
                r0=rnd(); r1=rnd(); rnd(); r3=rnd(); r4=rnd(); rnd()
                age=f-tick
                if age<0 or age>=L: continue
                aN=age/float(L-1)
                fi=aN*4.0 if (aN<1.0 and aN<FE[em]/L) else 1.0
                fo=(1.0-aN)*4.0 if aN>FO[em]/L else 1.0
                tm=fi if fi<fo else fo
                tm=0.0 if tm<0 else (1.0 if tm>1 else tm)
                fade=int(FMAX*tm)
                pxp=320.0+(r0*2.0-1.0)*AX[em]; pyp=200.0+(r1+r3-1.0)*AY
                y=int(pyp)
                if y<0 or y>=480: continue
                wl=W[em]*(0.5+r4)
                x0=int(pxp-wl/2.0); x1=int(pxp+wl/2.0)
                if x1<=0 or x0>=640: continue
                if x0<0: x0=0
                if x1>640: x1=640
                span=float(x1-x0)
                if span<=0: continue
                for x in range(x0,x1):
                    uN=(x-x0)/span
                    tx=int(uN*31.999)
                    o=(16*32+tx)*4
                    a=_fx5[o+3]
                    if not a or not fade: continue
                    d=can[y][x]
                    v0=d[0]+(_fx5[o]*a*fade)//65025; v1=d[1]+(_fx5[o+1]*a*fade)//65025; v2=d[2]+(_fx5[o+2]*a*fade)//65025
                    can[y][x]=(255 if v0>255 else v0,255 if v1>255 else v1,255 if v2>255 else v2,d[3])
            if f>=L:
                for _ in range(KF):
                    r0=rnd(); r1=rnd()
                    age=f-tick
                    if age<0 or age>=L: continue
                    aN=age/float(L-1)
                    fgt=aN*10.0 if aN<0.1 else (1.0 if aN<0.5 else (1.0-aN)*2.0)
                    fade=int(FF*fgt)
                    y=200+int((r1*2.0-1.0)*(AY+4.0)); x0=320+int((r0*2.0-1.0)*AX[0])-16
                    if y<0 or y>=480: continue
                    for dy in range(16):
                        yy=y+dy
                        if yy>=480: break
                        for dx in range(16):
                            xx=x0+dx*4
                            if xx<0 or xx>=640: continue
                            o=(dy*128+dx)*4
                            a=_fx43[o+3]; tb=_fx43[o+2]
                            if tb>a: a=tb
                            if not a or not fade: continue
                            d=can[yy][xx]
                            rs=(_fx43[o]*96)//255
                            v0=d[0]+(rs*a*fade)//65025; v1=d[1]+(_fx43[o+1]*a*fade)//65025; v2=d[2]+(tb*a*fade)//65025
                            can[yy][xx]=(255 if v0>255 else v0,255 if v1>255 else v1,255 if v2>255 else v2,d[3])

f=int(sys.argv[1]) if len(sys.argv)>1 else 120
AA=color0(f)
layer_tiles(13,0); layer_pulse(f); layer_tiles(3,2); layer_rings(f); fan(f); record10(AA); logo_halves()
blob=bytearray()
for row in can:
    for (r,g,b,a) in row: blob+=bytes([r,g,b,a])
open("/tmp/py_canvas.raw","wb").write(bytes(blob))
print(f"AA={AA} fnv={fnv(bytes(blob)):016X}")
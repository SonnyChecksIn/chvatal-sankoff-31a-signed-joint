"""Read or regenerate a signed table and check it twice, without floating point."""
from fractions import Fraction as F
from pathlib import Path
import hashlib,subprocess,sys,tempfile
root=Path(__file__).resolve().parent
def need(b):
    if not b:raise ValueError('price or table check failed')
def sha(p):
    with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def log(t,alt):
    need(1<t<2)
    v=(t-1)/(t+1) if alt else 1-1/t
    step=2 if alt else 1
    u,w=v.numerator,v.denominator
    scale=10**38
    a,b=scale*step*u,w
    low=0
    for j in range(150):
        low+=a//(b*(1+step*j))
        a*=u**step;b*=w**step
    need(F(a,b*(1+step*150))/(1-v**step)<1)
    return F(low,scale),F(low+151,scale)
y,*p=map(int,(root/'prices.txt').read_text().split())
D=10**16
need(len(p)==256 and D<y<2*D and all(D<2*i and i<D for i in p))
def report():
    for alt in (True,False):
        a,b=log(F(y,D),alt)
        raw=[log(F(D,u),alt) for u in p]
        lo=sum(i for i,j in raw)/(128*b)
        hi=sum(j for i,j in raw)/(128*a)
        out=hi*10**15//1+1
        need(F(out-1,10**15)<lo<=hi<F(out,10**15)<F('0.816744877547547'))
        print('atanh' if alt else 'log series','strict upper','0.'+str(out),flush=True)
def prices(scale,y=y,p=p,D=D):
    return ' '.join(str(u*b*scale//(2*D*D)) for u in p for b in (D,y))
def run(path):
    need(sys.byteorder=='little')
    signed=(root/'witness.sha256').read_text().split()[0]
    h=sha(path)
    need(h in (signed,'f7dcdd058d05567103877775874323b407bc53628e79f2d6c57f0f44681a2dd0'))
    with tempfile.TemporaryDirectory(dir=Path.cwd()) as tmp:
        d=Path(tmp)
        for stem in ('keys','regen','damp','relative','ordered'):
            subprocess.run(['g++','-march=native','-std=c++17','-O3','-fopenmp',root/(stem+'.cpp'),'-o',d/stem],check=True)
        keys=d/'keys.bin'
        with keys.open('wb') as f:subprocess.run([d/'keys','8'],stdout=f,check=True)
        need(sha(keys)=='b012b5a6863395e4df393cb898f6a82f5e3c05492adc4a23e9ba342c548cb9e8')
        table=path
        if h!=signed:
            table=d/'signed.i64'
            a,*b=map(int,(root/'base.txt').read_text().split())
            subprocess.run([d/'regen',keys,path,'1',table],text=True,input=prices(10**16,a,b,10**13),check=True)
            need(sha(table)==signed)
        print('verified input hash',signed,flush=True)
        a,*b=map(int,(root/'origin.txt').read_text().split())
        final=d/'updated.i64'
        log=subprocess.check_output([d/'damp',keys,table,'5',final],text=True,input=prices(10**18,a,b,10**16))
        need(log==(root/'sweep.log').read_text())
        table=final
        h=sha(table)
        need(h==(root/'witness.sha256').read_text().split()[2])
        print('verified updated SHA256',h,flush=True)
        a,*b=map(int,(root/'middle.txt').read_text().split())
        final=d/'final.i64'
        log=subprocess.check_output([d/'damp',keys,table,'5',final],text=True,input=prices(10**18,a,b,10**16))
        need(log==(root/'sweep2.log').read_text())
        table=final
        h=sha(table)
        need(h==(root/'witness.sha256').read_text().split()[4])
        print('verified final SHA256',h,flush=True)
        for cmd,scale in [([d/'relative',keys,table],10**19),([d/'ordered','8',keys,table],10**18)]:
            subprocess.run(cmd,text=True,input=prices(scale),check=True)
            # y must exceed 1, use a valid high price with large y.
            bad=prices(scale,39,[19]*256,20)
            t=subprocess.run(cmd,text=True,input=bad,capture_output=True)
            need(t.returncode==1)
            print(cmd[0].name,'excessive price rejected',flush=True)
if __name__=='__main__':
    report()
    if sys.argv[1:]==['--summary']:print('Arithmetic only')
    else:run(Path(sys.argv[1]))

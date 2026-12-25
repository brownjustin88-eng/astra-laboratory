import pandas as pd,matplotlib.pyplot as plt, numpy as np
from matplotlib.ticker import FuncFormatter
d=pd.read_csv('summary.csv').set_index('n')
p=pd.read_csv('packed.csv').groupby('n').median()
def pretty(x,_):
 return f'{x/2**20:g}M' if x>=2**20 else f'{x/1024:g}K' if x>=1024 else f'{x:g}'
fig,(a,b,c)=plt.subplots(3,1,figsize=(12,10),layout="constrained")
fig.suptitle('Ternary dot products on one Netcup virtual CPU',fontsize=19,ha='left',x=.055,weight='bold')
for ax in [a,b,c]:
 ax.spines[['top','right','left']].set_visible(False);ax.grid(axis='y',alpha=.24)
 ax.tick_params(length=0,pad=6)
 ax.set_xlabel('Input length in trits')
for ax in (a,c):
 ax.set_xscale('log',base=2);ax.set_xticks([64,256,1024,4096,16384,65536,262144,1048576,4194304,16777216,67108864,134217728])
 ax.xaxis.set_major_formatter(FuncFormatter(pretty))
 ax.set_xlim(56,170000000)
 ax.set_ylabel('Billion trit pairs / s')
z=d.loc[p.index]
a.set_title('The original AVX-512 loop peaks at 8,192 and settles near 11 billion pairs/s',loc='left')
a.plot(z.index,z.index/z.base_ns,'o-',label='Compiler optimized',color='#71829b')
a.plot(z.index,z.Gtrit,'o-',label='AVX-512 byte inputs',color='#067b79')
a.legend(frameon=False)
b.set_title('Short-vector speedup oscillates with the remainder after division by 32',loc='left')
v=d.loc[128:512];b.axhline(1,color='#41465b',ls='--');b.set_ylabel('Speedup vs compiler')
b.plot(v.index,v.gain,'o-',color='#945122');b.set_xticks(range(128,513,32))
for seed in ('25','26','27'):b.scatter(v.index,v[seed],color='#945122',alpha=.25,s=9)
c.set_title('Packing helps when the encoded state is reused',loc='left')
for k,label,color in [('packed_ns','Already packed','#067b79'),('byte_ns','Byte inputs','#71829b'),('repack_ns','Repack both each call','#945122')]:
 c.plot(p.index,p.index/p[k],'o-',label=label,color=color)
c.legend(frameon=False)
fig.supxlabel('K = 1,024    M = 1,048,576     •     Top panels use 27 trials per size. Bottom panel uses 9 with a fixed input address.',fontsize=10)
fig.savefig('Astra-Scaling.png',dpi=145)

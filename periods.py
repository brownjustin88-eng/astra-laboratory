import pandas as pd,numpy as np
for name in ('dense','control'):
 d=pd.read_csv(name+'.csv').groupby('n').median()
 for col in ('base_ns','vec_ns'):
    a=d[col].values
    delta=np.diff(a)
    r=lambda p:np.corrcoef(delta[:-p],delta[p:])[0,1]
    print(name,col,'lag 8/16/32/64',*[round(r(p),3) for p in (8,16,32,64)],'max lag 1-64',max(range(1,65),key=r))

import pandas as pd
import numpy as np
df=pd.concat([pd.read_csv(f'{i}.csv') for i in (25,26,27)])
df['gain']=df.base_ns/df.vec_ns
d=df.groupby('n').median()
d['Gtrit']=d.index/d.vec_ns
z=df.pivot_table(index='n',columns='seed',values='gain',aggfunc='median')
d=d.join(z)
d.to_csv('summary.csv')
print(d.loc[[6,64,72,96,120,128,192,256,512,729]+[2**i for i in range(10,28)],['gain','Gtrit',25,26,27]].round(2))

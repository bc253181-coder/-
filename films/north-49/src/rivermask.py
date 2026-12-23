# masks.py 之后运行一次：只保留莫日格勒河主河道，并把河岸做平滑
import numpy as np
from scipy import ndimage as ni
m=np.fromfile('geo/hulun.msk',np.uint8).reshape(1900,2200,4).copy()
l,n=ni.label(m[...,0]>70,structure=np.ones((3,3)))
s=np.bincount(l.ravel());s[0]=0
w=m[...,0]*ni.binary_dilation(l==s.argmax(),iterations=2)
m[...,0]=np.clip(ni.gaussian_filter(w.astype(np.float32),.6)*1.12,0,255)
m.tofile('geo/hulun.msk')

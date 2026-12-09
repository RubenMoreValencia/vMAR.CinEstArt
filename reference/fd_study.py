"""Independent study of central-FD step size, no runtime parity claim."""
import argparse,csv,math
from oracle_fk import cases,ref_model
from oracle_diff import jac_ref,dot_rows,fd_twist
p=argparse.ArgumentParser();p.add_argument('--out',required=True);args=p.parse_args()
_,f,pa,k,a,h,_=next(cases());q=[.65,.25,.4];v=[-.3,.7,.5];pt=[1.,0,0];T=ref_model(f,pa,k,a,h,q);exact=dot_rows(jac_ref(pa,k,a,T,0,pt),v)
with open(args.out,'w',newline='') as o:
 w=csv.writer(o);w.writerow(['h','max_error_point','max_error_body','max_error_spatial','reference_only'])
 for eps in [10.**(-i) for i in range(1,11)]:
  plus=ref_model(f,pa,k,a,h,[x+eps*y for x,y in zip(q,v)]);minus=ref_model(f,pa,k,a,h,[x-eps*y for x,y in zip(q,v)]);D=fd_twist(T[0],plus[0],minus[0],pt,eps);err=[abs(x-y) for x,y in zip(D,exact)];w.writerow([eps,max(err[:3]),max(err[3:9]),max(err[9:]),1])

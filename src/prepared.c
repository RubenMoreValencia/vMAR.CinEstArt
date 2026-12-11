#include <vmar_cinestart/prepared.h>
#include "fk_internal.h"
#include "prepared_internal.h"
#include <stdlib.h>
#include <string.h>

int vmar_cin_prepared_abi(void){return VMAR_CIN_PREPARED_ABI;}

vmar_cin_status vmar_cin_prepared_query(const vmar_cin_prepared_model *m,size_t *n,vmar_cin_dimensions *dim){
 if(!vmar_cin_prepared_valid(m)||!n||!dim)return VMAR_CIN_ARGUMENT;
 *n=m->n;*dim=m->dim;return VMAR_CIN_OK;
}
size_t vmar_cin_prepared_storage_bytes(const vmar_cin_prepared_model *m){
 return vmar_cin_prepared_valid(m)?sizeof *m:0;
}

vmar_cin_status vmar_cin_prepared_create(const vmar_cin_body *b,size_t n,
 const double *axes,size_t ac,const vmar_geo_se3 *home,size_t hc,
 vmar_cin_prepared_model **out,vmar_cin_prepared_detail *d){
 if(!d)return VMAR_CIN_ARGUMENT;
 *d=(vmar_cin_prepared_detail){SIZE_MAX,0,0};
 if(!out)return VMAR_CIN_ARGUMENT;
 *out=NULL;
 if(!b||!axes||!home||!n)return VMAR_CIN_ARGUMENT;
 if(n>VMAR_CIN_MAX_BODIES)return VMAR_CIN_CAPACITY;
 if(ac!=3*n||hc!=n)return VMAR_CIN_ARGUMENT;
 vmar_cin_prepared_model *m=calloc(1,sizeof *m);
 if(!m)return VMAR_CIN_CAPACITY;
 m->n=n;
 memcpy(m->bodies,b,n*sizeof *b);
 memcpy(m->axes,axes,3*n*sizeof *axes);
 memcpy(m->home,home,n*sizeof *home);
 vmar_cin_status s=vmar_cin_topology(m->bodies,n,m->order,m->offset,n,&m->dim);
 if(s){free(m);return s;}
 double q[VMAR_CIN_MAX_BODIES]={0};
 vmar_geo_se3 pose[VMAR_CIN_MAX_BODIES];vmar_cin_fk_detail fd;
 s=vmar_cin_fk_topology(m->bodies,n,m->axes,3*n,m->home,n,
    m->dim.nq?q:NULL,m->dim.nq,m->order,m->offset,&m->dim,pose,n,&fd);
 if(s){d->body=fd.body;d->geo=fd.geo;free(m);return s;}
 m->magic=VMAR_CIN_PREPARED_MAGIC;
 *out=m;
 return VMAR_CIN_OK;
}

void vmar_cin_prepared_destroy(vmar_cin_prepared_model *m){
 if(!m)return;
 m->magic=0;
 free(m);
}

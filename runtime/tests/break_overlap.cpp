// SPDX-License-Identifier: GPL-3.0-only
#include "rhythmer/engine/break_manipulator.h"
#include <cmath>
#include <cstdio>
using namespace rhythmer;
int main(){
 bool failed=false;
 SampleData loop;loop.frames=48000;loop.left.resize(loop.frames);for(int i=0;i<48000;i++)loop.left[i]=.5f*sin(i*.03f);
 for(int mode=0;mode<2;mode++){
 BreakManipulator live,seq,restored;for(auto* p:{&live,&seq,&restored}){p->configure(2,0);p->sources(&loop,&loop);p->tempo(1200);p->transport(true,0);p->param(9,mode);p->note(36,127);}
 unsigned a=0,b=0;
 for(int j=0;j<1200;j++){
 if(j==90){live.live_note(8,127);seq.note(8,127);restored.note(8,127);}
 if(j==220){live.live_note(13,127);seq.note(13,127);restored.note(13,127);}
 if(j==380){live.live_off(13);seq.off(13);restored.off(13);restored.note(8,127);}
 float x[32]{},y[32]{},z[32]{},r[32]{};live.render(x,r,32,44100);seq.render(y,r,32,44100);restored.render(z,r,32,44100);
 if(j>=580)for(int i=0;i<32;i++){a+=fabs(x[i]-y[i])>1e-5;b+=fabs(x[i]-z[i])>1e-5;}
 }printf("CHOP=%d live_vs_notes=%u live_vs_retrigger=%u / 19840\n",mode,a,b);failed |= (a || b);}
 return failed?1:0;
}

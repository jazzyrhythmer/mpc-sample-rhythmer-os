// SPDX-License-Identifier: GPL-3.0-only
#include "rhythmer/engine/break_manipulator.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
using namespace rhythmer;

static void require(bool ok,int pad,int last){
    if(!ok){std::fprintf(stderr,"slice %d last frame %d\n",pad+1,last);std::exit(1);}
}
int main(){
    PadSound pads[16]{};
    SampleData a,b;
    a.frames=176400;b.frames=192000;b.rate=48000;
    for(auto* s:{&a,&b}){
        s->left.resize(s->frames);
        for(unsigned n=0;n<s->frames;++n)s->left[n]=.3f*std::sin(n*.058);
    }
    for(unsigned i=0;i<16;++i){pads[i].start=i*11025;pads[i].end=(i+1)*11025;}
    for(int seq:{0,1})for(int gate:{0,1})for(int i=0;i<16;i++){
        BreakManipulator m;m.configure(2,0);m.sources(&a,&b,pads);m.tempo(1200);m.transport(seq,0);
        m.note(36+i,120,gate?PadPlay::Gate:PadPlay::OneShot);
        int last=-1;
        for(int n=0;n<44100;n+=128){
            if(!gate&&n==2048)m.off(36+i);
            float l[128]{},r[128]{};m.render(l,r,128,44100);
            for(int j=0;j<128;j++)if(std::abs(l[j])>.0001)last=n+j;
        }
        require(last>10900&&last<11040,i,last);
    }
    // The selected interval is silent. Even a single interpolated frame
    // from either adjacent interval would be audible.
    for(int source:{0,1,2})for(int fx=-1;fx<16;++fx){
        for(auto& p:pads){p.start=44100;p.end=52920;}
        for(auto* s:{&a,&b}){
            std::fill(s->left.begin(),s->left.end(),.7f);
            std::fill(s->left.begin()+s->frames/4,s->left.begin()+s->frames*3/10,0.f);
        }
        BreakManipulator m;m.configure(2,1);m.sources(&a,&b,pads);m.tempo(1200);
        if(source==1)m.note(17,127);
        m.note(52,127,PadPlay::OneShot);
        if(fx>=0)m.live_note(fx,127);
        for(int n=0;n<16000;n+=128){
            if(source==2&&n==2048)m.note(17,127);
            float l[128]{},r[128]{};m.render(l,r,128,44100);
            for(float v:l)require(v==0,0,n);
        }
        m.stop();pads[0].start=0;pads[0].end=4410;
        m.note(52,127,PadPlay::OneShot);
        int last=-1;
        for(int n=0;n<12000;n+=128){
            float l[128]{},r[128]{};m.render(l,r,128,44100);
            for(int j=0;j<128;j++)if(std::abs(l[j])>.0001)last=n+j;
        }
        require(last>4300&&last<4430,0,last);
    }
    std::puts("Break bounds OK: 64 pad cases, 51 trimmed A/B and PERF cases, retrim without reload");
}

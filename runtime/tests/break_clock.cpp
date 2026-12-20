// SPDX-License-Identifier: GPL-3.0-only
#include "rhythmer/engine/break_manipulator.h"
#include <cassert>
#include <cstdio>
using namespace rhythmer;
int main(){
    SampleData a,b;
    for(auto* s:{&a,&b}) {s->frames=48000;s->left.resize(s->frames,0.2f);}
    for(unsigned rate:{44100u,48000u}) for(unsigned tick:{1u,4u,5u,137u,239u,240u,960u,3840u}) {
        BreakManipulator m;
        m.configure(2,0);m.sources(&a,&b);m.tempo(1200);m.transport(true,tick);
        m.live_note(17,1);
        float l[32]{},r[32]{};
        unsigned frames=0;
        while(!m.source() && frames<rate/4){m.render(l,r,32,rate);frames+=32;}
        unsigned due=(tick/5)%48 ? (240-tick%240)*rate/1920 : 0;
        assert(m.source()==1 && frames>=due && frames<=due+72);
        m.note(16,1);assert(m.source()==0);
        m.transport(false,0);m.live_note(17,1);assert(m.source()==1);
    }
    puts("Break clock OK");
}

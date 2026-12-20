// SPDX-License-Identifier: AGPL-3.0-only
void performance_sheet(Paint& p,const Snapshot& s,CardSheet& m){
    const auto& u=s.ui.perf;
    using J=juce::String;
    std::array<unsigned,16> hits{};
    m.knobs=false;m.current=s.ui.sheet_row;
    auto item=[&](J label,J value){m.items[m.count++]={Icon::Dice,label,value};};
    auto id=[](unsigned n){return J::charToString('A'+n/16)+J(1+n%16);};
    switch(s.ui.gen8_mode){
    case Arrange:{
        unsigned bars=u.form==1?16:u.form==2?64:40;
        m.chip="ARRANGE";m.title="BARS "+J(1+u.startBar)+"-"+J(u.startBar+bars);
        item("TRACKS "+J(1+u.first)+"-"+J(4+u.first),"PAD 1-13: START");
        item("LENGTH",J(bars)+" BARS");
        item("PARTS",u.style==1?"JUNGLE":u.style==2?"TECHNO":"CLASSIC");
        item("BREAK TRACK",u.extra<0?J("OFF"):"T"+J(u.extra+1));
        if(u.extra>=0)item("BREAK CLIP",id(u.clip));
        for(unsigned i=0;i<7;++i){
            J tracks;
            for(unsigned j=0;j<4;++j)if(partMask(u.style,i)>>j&1)tracks+=" "+J(1+u.first+j);
            item(J(partLength(u.form,i))+"B "+J(sections[i]), "T"+tracks+(u.extra>=0&&(u.parts>>i&1)?" +"+J(1+u.extra):""));
        }
        break;
    }
    case Keep:{
        m.chip="KEEP PERF";m.title=u.destination<0?"NO FREE CLIP":"SAVE TO "+id(u.destination);
        item("LENGTH",J(u.bars)+(u.bars==1?" BAR":" BARS"));
        item("END",u.aligned?"LAST BAR LINE":"AT STOP");
        if(u.overflow)item("CAPTURE","BUFFER FULL");
        else if(u.aligned&&u.available>=u.bars)item(u.bars==1?"BAR":"BARS",u.bars==1?J(u.available):J(1+u.available-u.bars)+"-"+J(u.available));
        else item("FULL BARS",J(u.available));
        item("TRIM END",J(u.aligned?u.offset:0)+" TICKS");
        item("SOURCE",id(s.track().pattern));
        item("COPY",u.listening?"PREVIEW ON":"NEW CLIP");
        break;
    }
    case Lane:{
        auto slot=16*drum_bank(s.track())+u.pad;
        auto voice=s.ui.drum_voices.at(drum_first_key+slot);
        m.chip=id(slot)+(u.tail?" END":" START");

        unsigned length=laneLength(s.pattern,drum_first_key+slot);
        unsigned steps=(length+sixteenth_ticks-1)/sixteenth_ticks;
        unsigned first=u.tail&&steps>16?steps-16:0;
        for(unsigned i=first;i<std::min(steps,first+16);++i){
            hits[i-first]=laneHit(u,i,steps);
        }
        m.title="";
        item((u.locks>>u.pad&1)?"LOCKED":"PAD",voice?voice:"EMPTY");
        item("ROLE",roles[u.role]);
        item("K1 DENSITY",J(u.density)+"%");
        item("K2 GHOST",J(u.ghost)+"%");
        item("K3 END FILL",J(u.fill)+"%");
        item("VARIATION",J(u.seed));
        item("SYNCOPATION",J(u.sync)+"%");
        break;
    }
    case Snaps:{
        static const char* times[]={"NOW","1 BEAT","1 BAR","2 BARS","4 BARS","FADER"};
        static const char* curves[]={"LINEAR","SLOW START","FAST START"};
        static const char* scope[]={"ALL","LEVEL + PAN","MUTES","SENDS","SAMPLE FILTER"};
        m.chip="MIX SNAP";
        if(u.duration==5){
            m.title=u.left<0?J("CHOOSE A"):u.right<0?"P"+J(1+u.left)+" / CHOOSE B":
              "P"+J(u.left+1)+" > P"+J(u.right+1)+(u.picked?" / "+J(u.progress)+"%":J(" / LOWER"));
        }else m.title=u.selected<0?J("PAD TO RECALL"):"PAD "+J(u.selected+1)+" / "+J(u.matches)+" TR";
        item("K1 TIME",times[u.duration]);
        item("K2 CURVE",curves[u.curve]);
        if(u.duration==5)item("FADER",u.picked?J(u.matches)+" TRACKS":J("START AT 0"));
        else if(u.scope==2)item("AMOUNT","100% / FIXED");
        else item("K3 AMOUNT",J(u.amount)+(u.amount<100?"% / NO MUTES":"%"));
        item("SCOPE",scope[u.scope]);
        if(u.remaining)item("BEATS LEFT",J(float(u.remaining)/ticks_per_quarter,1));
        else item("SHIFT SAVE","ERASE CLEAR");
        item("SLOTS 1-16","");
        break;
    }
    }
    card_sheet(p,m);
    if(s.ui.gen8_mode==Lane){
        for(unsigned i=0;i<16;++i){
            int height=hits[i]>90?12:hits[i]>60?8:hits[i]?5:2;
            p.fill(94+13*i+4*(i/4),39-height,9,height,hits[i]?colour::text:colour::dim);
        }
    }
    if(s.ui.gen8_mode==Snaps){
        for(unsigned i=0;i<16;++i){
            bool lit=(u.slots>>i)&1;
            bool active=u.duration==5?(int(i)==u.left||int(i)==u.right):int(i)==u.selected;
            p.fill(200+6*i+3*(i/4),227-(active?8:5),4,active?8:5,lit?colour::text:colour::dim);
        }
        if(u.duration==5&&u.picked){
            p.fill(45,158,100,2,colour::dim);
            if(u.progress)p.fill(45,158,u.progress,2,colour::text);
        }
    }
}

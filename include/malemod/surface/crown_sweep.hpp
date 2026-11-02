#pragma once
#include <cstddef>
#include <cstring>
#include <memory>

namespace malemod::surface::crown_sweep {
struct Anchor { unsigned short id; float gradient[2][3]; };
struct Row { unsigned short id,frame; float fraction,delta[2][3]; };
#include "crown_sweep_data.inc"

// Evaluate on the completed canonical surface, before clothing or character
// retargeting. Local least-squares frames carry bend, twist and slider scale.
template<class V,std::size_t N,class Rotate,class Pack>
void Apply(V (&p)[N],unsigned char* packed,const unsigned short* triangles,float flaccid,Rotate rotate,Pack pack){
    static_assert(N==17528,"Crown binding requires canonical neck-render topology");
    struct Scratch { V step[N]{},before[N]{},after[N]{}; };
    static thread_local std::unique_ptr<Scratch> scratch;
    if(!scratch) scratch=std::make_unique<Scratch>();
    auto& w=*scratch;
    V frames[16][2][3]{};
    for(unsigned g=0;g<16;++g){
        const auto origin=p[anchors[g*32].id];
        for(unsigned j=0;j<32;++j){
            const auto& a=anchors[g*32+j];const V v=p[a.id]-origin;
            for(unsigned state=0;state<2;++state)
                for(unsigned k=0;k<3;++k)frames[g][state][k]=frames[g][state][k]+v*a.gradient[state][k];
        }
    }
    for(const auto& r:rows){
        V d{};
        for(unsigned state=0;state<2;++state){
            const float weight=state?flaccid:1-flaccid;
            if(weight==0)continue;
            for(unsigned k=0;k<3;++k){
                auto a=frames[r.frame][state][k],b=frames[r.frame+1][state][k];
                d=d+(a+(b-a)*r.fraction)*(weight*r.delta[state][k]);
            }
        }
        w.step[r.id]=d;
    }
    for(auto i:normalVertices){w.before[i]={};w.after[i]={};}
    for(auto face:normalFaces){
        const auto* tri=triangles+3*face;
        auto a=tri[0],b=tri[1],c=tri[2];
        const V e=p[b]-p[a],g=p[c]-p[a];
        V n=Cross(e,g),m=Cross(e+(w.step[b]-w.step[a]),g+(w.step[c]-w.step[a]));
        for(auto i:{a,b,c}){w.before[i]=w.before[i]+n;w.after[i]=w.after[i]+m;}
    }
    for(const auto& r:rows){
        p[r.id]=p[r.id]+w.step[r.id];
        std::memcpy(packed+32*r.id,&p[r.id],12);
    }
    for(auto i:normalVertices){
        if(Dot(w.before[i],w.before[i])<1.e-16f||Dot(w.after[i],w.after[i])<1.e-16f)continue;
        for(auto offset:{12,16}){
            auto* v=packed+32*i+offset;
            V basis{v[0]/127.5f-1,v[1]/127.5f-1,v[2]/127.5f-1};
            basis=rotate(basis,w.before[i],w.after[i]);
            v[0]=pack(basis.x);v[1]=pack(basis.y);v[2]=pack(basis.z);
        }
    }
}
}

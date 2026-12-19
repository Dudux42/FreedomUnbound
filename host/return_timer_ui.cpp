#include "return_timer.hpp"
#include "mod_overlay.hpp"
#include "imgui.h"
#include <algorithm>
#include <cstdio>
namespace portablekit::fu::return_timer {
namespace {
void enable(const std::filesystem::path &) { set_enabled(true);std::puts("[return-timer] enabled");std::fflush(stdout); }
void disable() { set_enabled(false); }
bool visible() { return snapshot().frames!=0; }
void draw() {
    const auto data=snapshot();if(!data.frames)return;
    const auto *vp=ImGui::GetMainViewport();
    const float scale=std::clamp(vp->Size.y/544.f,.65f,3.f);
    const float width=150*scale,height=56*scale;
    const ImVec2 at{vp->Pos.x+(vp->Size.x-width)*.5f,vp->Pos.y+80*scale};
    auto *list=ImGui::GetForegroundDrawList();auto *font=ImGui::GetFont();
    const auto ink=data.seconds<=10 ? IM_COL32(255,112,84,255) : IM_COL32(255,238,199,255);
    const ImVec2 end{at.x+width,at.y+height};
    list->AddRectFilled(at,end,IM_COL32(12,25,20,238),3*scale);
    list->PushClipRect(at,end,true);
    for(float y=at.y+17*scale;y<end.y-3*scale;y+=10*scale) {
        for(float x=at.x+5*scale;x<end.x-3*scale;x+=12*scale) {
            const float offset=(static_cast<int>((y-at.y)/(10*scale))&1)*6*scale;
            const ImVec2 p{x+offset,y};
            list->AddLine({p.x-2*scale,p.y},{p.x,p.y-2*scale},IM_COL32(43,72,48,105),scale);
            list->AddLine({p.x,p.y-2*scale},{p.x+2*scale,p.y},IM_COL32(43,72,48,105),scale);
            list->AddLine({p.x+2*scale,p.y},{p.x,p.y+2*scale},IM_COL32(43,72,48,105),scale);
            list->AddLine({p.x,p.y+2*scale},{p.x-2*scale,p.y},IM_COL32(43,72,48,105),scale);
        }
    }
    list->PopClipRect();
    list->AddRect(at,end,IM_COL32(11,15,14,255),3*scale,0,2*scale);
    list->AddRect({at.x+2*scale,at.y+2*scale},{end.x-2*scale,end.y-2*scale},IM_COL32(190,132,72,245),2*scale,0,scale);
    list->AddRect({at.x+4*scale,at.y+4*scale},{end.x-4*scale,end.y-4*scale},IM_COL32(113,83,53,220),1*scale,0,scale);
    for(float x:{at.x+7*scale,end.x-7*scale}) {
        for(float y:{at.y+7*scale,end.y-7*scale}) {
            list->AddCircleFilled({x,y},1.5f*scale,IM_COL32(221,181,119,255),8);
            list->AddCircle({x,y},2.4f*scale,IM_COL32(49,39,28,255),8,scale*.7f);
        }
    }
    const char *label="R E T U R N   I N";
    const auto label_size=font->CalcTextSizeA(9*scale,10000,0,label);
    list->AddText(font,9*scale,{at.x+(width-label_size.x)*.5f,at.y+7*scale},IM_COL32(227,195,137,255),label);
    list->AddLine({at.x+12*scale,at.y+19*scale},{end.x-12*scale,at.y+19*scale},IM_COL32(166,119,70,190),scale);
    char time[24];std::snprintf(time,sizeof(time),"%02u:%02u",data.seconds/60,data.seconds%60);
    const auto extent=font->CalcTextSizeA(25*scale,10000,0,time);
    const ImVec2 time_at{at.x+(width-extent.x)*.5f,at.y+23*scale};
    list->AddText(font,25*scale,{time_at.x+scale,time_at.y+scale},IM_COL32(0,0,0,210),time);
    list->AddText(font,25*scale,time_at,ink,time);
}
}
void register_renderer() {
    static const bool registered=mod_overlay::register_provider({"return-timer",{"return_timer"},enable,disable,visible,draw});
    (void)registered;
}
}

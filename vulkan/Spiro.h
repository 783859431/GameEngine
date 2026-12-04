#pragma once
#include "engine/EngineTestMain.h"
#include "engine/render/PolygonRender.h"
class Spiro: public VulkanEngine
{
    Circle c1; 
    bool show1 = true;
    bool show2 = true;
    Circle c2;
    float ro;
    float speed;
    float theta;
    bool start;
    float px;
    float py;
    bool showRo = true;
    glm::vec4 c1Color;
    glm::vec4 c2Color;
    glm::vec4 lineColor;
    RenderTexture renderTexure;
    PolygonRender render;
    void UserInit() override;
    void UserUpdate(CommandBuffer& cmd, int currentFrame) override;
    void UserClean() override;
    void DrawUI(CommandBuffer& cmd);

};


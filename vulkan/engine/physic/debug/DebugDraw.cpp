#include "../../render/PolygonRender.h"
#include "DebugDraw.h"
void drawPoly(const b2Vec2* vertices, int vertexCount, b2HexColor color, void* context) {

    // g_poly->drawPolygon((Point*)(vertices),vertexCount);
}

void DrawSolidPolygonFcn(
    b2Transform t,
    const b2Vec2* vertices,
    int vertexCount,
    float radius,
    b2HexColor color,
    void* context)
{
    Transform2d trs;
    trs.x = t.p.x;
    trs.y = t.p.y;
    trs.s = t.q.s;
    trs.c = t.q.c;
    PolygonRender* ployRender = (PolygonRender*)context;
    ployRender->drawPolygon(trs, (Point*)vertices, vertexCount, radius, { 1,0,0,1 });
}

void DrawCircleFcn(b2Vec2 center, float radius, b2HexColor color, void* context)
{

}

void DrawSolidCircleFcn(b2Transform t, float radius, b2HexColor color, void* context)
{
    Transform2d trs;
    trs.x = t.p.x;
    trs.y = t.p.y;
    trs.s = t.q.s;
    trs.c = t.q.c;
    PolygonRender* ployRender = (PolygonRender*)context;
    ployRender->drawCircle(trs, radius, { 0,1,0,1 });
}

void DrawSolidCapsuleFcn(b2Vec2 p1, b2Vec2 p2, float radius, b2HexColor color, void* context)
{

}

void DrawSegmentFcn(b2Vec2 p1, b2Vec2 p2, b2HexColor color, void* context)
{

}
b2DebugDraw debugdraw = {0};
bool init = false;
void DrawColliders(void* renderer,b2WorldId world)
{

    if (!init)
    {

        debugdraw = { 0 };
        debugdraw.DrawPolygonFcn = drawPoly;
        debugdraw.DrawSolidPolygonFcn = DrawSolidPolygonFcn;
        debugdraw.DrawCircleFcn = DrawCircleFcn;
        debugdraw.DrawSolidCircleFcn = DrawSolidCircleFcn;
        debugdraw.DrawSolidCapsuleFcn = DrawSolidCapsuleFcn;
        debugdraw.DrawSegmentFcn = DrawSegmentFcn;
        debugdraw.context = renderer;
        debugdraw.drawShapes = true;
        init = true;
    }

    b2World_Draw(world, &debugdraw);

}
#pragma once
#include "engine/EngineTestMain.h"
#include "engine/physic/BallCollider2D.h"
#include "engine/physic/PolyCollider.h"
#include "engine/physic/BoxCollider2D.h"
#include "engine/physic/PhysicWorld.h"
#include "engine/render/font/TextRender.h"
#include "engine/edit/SpEditor.h"
#include "engine/render/SpriteSheet.h"
#define SHAPE_TABLE(X) \
        X(RIGHT_TRIANGLE,"rt") \
        X(TRIANGLE,"tri") \
        X(QUAD,"qud") \
        X(SBALL,"ball")

#define MAT_TABLE(X) \
        X(WOOD,"wood") \
        X(GLASS,"glass") \
        X(ROCK,"rock") \
        X(TNT,"tnt")

#define STATE_TABLE(X) \
        X(PERFECT,"1") \
        X(SLIGHT_HURT, "2") \
        X(MODRATE_HURT, "3") \
        X(SERIOUS_HURT, "4") 


enum BlockShape{
#define X(name,str) name,
    SHAPE_TABLE(X)
#undef X
     SHAPE_COUNT
};
enum BlockMat {
#define X(name,str) name,
    MAT_TABLE(X)
#undef X
    MAT_COUNT
};
enum BlockState {
#define X(name,str) name,
    STATE_TABLE(X)
#undef X
    STATE_COUNT
};
//const char* arr[] = { "","" };
//
enum BirdState {
    Ready,
    Flying,
    Collide
};


enum BirdType {
    YellowBird,
    BlueBird,
    RedBird,
    BombBird,
    EggBird,
    MouseBird
};



class Bird {

public:
    BirdState state = BirdState::Ready;
    BirdType  type;
    BallCollider2D* collider = 0;
    Sprite* sp = 0;
    bool destroy = false;
    bool skillUsed = false;
    std::string name ="";
    float liveTime = 0;
    virtual ~Bird() {
        if (sp)
            delete sp;
        if (collider)
            delete collider;
    }
    virtual void Update(float dt) 
    {
        if (state != Collide)
        {
            return;
        }
        if (liveTime < 8)
        {
            liveTime += dt;
        }
        else
        {
            destroy = true;
            return;
        }
        if (sp->transform.x > 50 || sp->transform.y > 50)
        {
            destroy = true;
            return;
        }
        glm::vec2 v = collider->getLinearVelocity();
        if (glm::length(v) < 0.5f)
        {
            destroy = true;
        }

    };
    virtual void PerformSkill() = 0;
    virtual void Reset() = 0;
    virtual void  Fly(const glm::vec2& v) = 0;
    virtual void onCollide() {
        this->state = Collide;
        
    }
    virtual void Draw(SpriteRender& rd) {
        if(sp)
            rd.drawSprite(sp);
    }
    // 
    //
    
};
class CRedBird:public Bird{
public:
    CRedBird() {
        type = BirdType::RedBird;
        name = "red.png";
    }
    void PerformSkill() override
    {
    }

    void Update(float dt) override
    {
        Bird::Update(dt);
        this->sp->transform = collider->getTransform();


    }

    void Fly(const glm::vec2& v)
    {
        this->state = BirdState::Flying;
        this->collider->setEnabled(true);
        this->collider->setLinearVelocity(v);
       // this->collider->setAngularVelocity(5);
    }

    void Reset() {
        this->state = BirdState::Ready;
        this->skillUsed = false;
        this->collider->setEnabled(false);

    }
};
class CMouseBird :public Bird {

public:
    CMouseBird()
    {
        type = BirdType::MouseBird;
        name = "mu4.png";
    }

    void PerformSkill() override
    {
        if (state == Flying && !skillUsed)
        {
            glm::vec2 vel = collider->getLinearVelocity();
            auto n = glm::normalize(vel);
            n *= -3000;
            n.y = 0;
            collider->applyLinearImplush(n);
            collider->setAngularVelocity(5);
            skillUsed = true;
        }
    }

    void Update(float dt) override
    {
        Bird::Update(dt);
        this->sp->transform = collider->getTransform();

        if (Input::Mouse::MouseButtonDown(Input::RightButton))
        {
            PerformSkill();
        }

    }

    void Fly(const glm::vec2& v)
    {
        this->state = BirdState::Flying;
        this->collider->setEnabled(true);
        this->collider->setLinearVelocity(v);
       // this->collider->setAngularVelocity(5);
    }

    void Reset() {
        this->state = BirdState::Ready;
        this->skillUsed = false;
        this->collider->setEnabled(false);

    }

};
class CYellowBird :public Bird {


public:
    CYellowBird() 
    {
        type = BirdType::YellowBird;
        name = "yellow.png";
    }

    void PerformSkill() override
    {
        if (state == Flying && !skillUsed)
        {
            glm::vec2 vel = collider->getLinearVelocity();
            vel *= 2;
            collider->setLinearVelocity(vel);
            skillUsed = true;
        }
    }

    void Update(float dt) override
    {
        Bird::Update(dt);
        this->sp->transform = collider->getTransform();

        if (Input::Mouse::MouseButtonDown(Input::RightButton))
        {
            PerformSkill();
        }
        
    }

    void Fly(const glm::vec2& v )
    {
        this->state = BirdState::Flying;
        this->collider->setEnabled(true);
        this->collider->setLinearVelocity(v);
       // this->collider->setAngularVelocity(5);
    }
    void Reset() {
        this->state = BirdState::Ready;
        this->skillUsed = false;
        this->collider->setEnabled(false);

    }

};
class Egg {
public:
    BallCollider2D* colli = 0;
    Sprite* sp = 0;
    bool destroy = false;
public:
    void Update()
    {
        sp->transform = colli->getTransform();

    }
    ~Egg() {
        if (colli)
            delete colli;
        if (sp)
            delete sp;
    }
};
class CEggBird :public Bird {
    Egg* egg = 0;

public:
    Sprite* spEgg = 0;
    CEggBird() {
        type = BirdType::EggBird;
        name = "eg_1.png";
    }
    ~CEggBird() {
        if (spEgg)
            delete spEgg;
        if (egg)
            delete egg;
    }
    void PerformSkill() override{
        if (!skillUsed&& state == Flying) {
            if (!egg) {
                egg = new Egg();
            }
             skillUsed = true;
             glm::vec2 pos = this->collider->getPosition();
             pos.y += 3;
             egg->sp = new Sprite();
             *egg->sp = *spEgg;
             egg->colli = new BallCollider2D(
                 PhysicWorld::Inst().worldId,
                 pos, 1.0f, 0);
             
             egg->colli->setHitCallback(
                 [=](Collider* self, Collider* other, b2ContactHitEvent& e) {
                    
                     egg->destroy = true;
                 });
             egg->colli->setBodyUserData(0);
             this->collider->setLinearVelocity({ 0,-10});
             egg->colli->setLinearVelocity({ 0,10 });



        }
        
    }

    void Update(float dt) override
    {
        Bird::Update(dt);
        this->sp->transform = collider->getTransform();
        if (egg)
        {
            if (egg->destroy)
            {
                delete egg;
                egg = 0;
            }
            else
            {
                egg->Update();
            }
             
        }
        if (Input::Mouse::MouseButtonDown(Input::RightButton))
        {
            PerformSkill();
        }

    }

    void Fly(const glm::vec2& v)
    {
        this->state = BirdState::Flying;
        this->collider->setEnabled(true);
        this->collider->setLinearVelocity(v);
       // this->collider->setAngularVelocity(5);
    }
    void Reset() {
        this->state = BirdState::Ready;
        this->skillUsed = false;
        this->collider->setEnabled(false);

    }
    void Draw(SpriteRender& rd)
    {
        if (egg)
        {
            rd.drawSprite(egg->sp);
        }

        Bird::Draw(rd);
    }
   
};
class CBlueBird :public Bird {

    std::vector<CBlueBird*> gens;
    
    bool isSplit = false;
public:
    glm::vec2 RotateVector(glm::vec2 v, float angle)
    {
        float c = glm::cos(glm::radians(angle));
        float s = glm::sin(glm::radians(angle));
        return glm::vec2(v.x * c - v.y * s,v.x * s + v.y * c);
    }
    CBlueBird() {
        type = BirdType::BlueBird;
        name = "blue_1.png";
    }
    CBlueBird(bool isSpt) {
        isSplit = isSpt;
        
    }
    void PerformSkill() override {
        if (isSplit||state!=Flying||skillUsed) 
            return;
        skillUsed = true;
        //获取当前的物体的速度和位置
        Transform2d tr = collider->getTransform();
        glm::vec2 v2 = collider->getLinearVelocity();
        glm::vec2 rot1 = RotateVector(v2,30);
        glm::vec2 rot2 = RotateVector(v2,-30);
        //创建分身
        CBlueBird* bd =  new CBlueBird(true);
        gens.push_back(bd);

        bd->sp = new Sprite();
        bd->sp->texture = this->sp->texture;
        bd->sp->rawPos = this->sp->rawPos;
        bd->sp->w = this->sp->w;
        bd->sp->h = this->sp->h;

        bd->collider = new BallCollider2D(
            PhysicWorld::Inst().worldId,
            {3,15}, 1.0f, 0);
        bd->collider->setHitCallback([bd](Collider* self, Collider* other, b2ContactHitEvent& hitevent) {bd->onCollide(); });
        tr.y += 2.5;
        bd->collider->setTransform(tr);
        bd->collider->setLinearVelocity(rot1);
        bd->collider->enableHitEvent(true);
        bd->collider->setBodyUserData(0);

        bd = new CBlueBird(true);
        bd->sp = new Sprite();
        bd->sp->texture = this->sp->texture;
        bd->sp->rawPos = this->sp->rawPos;
        bd->sp->w = this->sp->w;
        bd->sp->h = this->sp->h;
        gens.push_back(bd);

        bd->collider = new BallCollider2D(
            PhysicWorld::Inst().worldId, { 3,15 }, 1.0f, 0);
        bd->collider->setHitCallback([bd](Collider* self, Collider* other, b2ContactHitEvent& hitevent) {bd->onCollide(); });
        bd->collider->setBodyUserData(0);
        tr.y += -5;
        bd->collider->enableHitEvent(true);
        bd->collider->setTransform(tr);
        bd->collider->setLinearVelocity(rot2);
        //
    }

    void Update(float dt) override
    {
        if (!isSplit)
            Bird::Update(dt);//只有本体才需要判断是否销毁
        if (!isSplit) {
            for (auto it : gens)
            {
                it->Update(dt);//更新分身的位置
            }
        }
        this->sp->transform = collider->getTransform();

        if (Input::Mouse::MouseButtonDown(Input::RightButton))
        {
            PerformSkill();
        }

    }

    void Fly(const glm::vec2& v)
    {
        this->state = BirdState::Flying;
        this->collider->setEnabled(true);
        this->collider->setLinearVelocity(v);
       // this->collider->setAngularVelocity(5);
    }


    void Reset() {
        this->state = BirdState::Ready;
        this->skillUsed = false;
        if (!isSplit)
        {
            for (auto it : gens)
            {
                delete it;
            }
            gens.clear();
        }
        //this->collider->setEnabled(false);

    }


    void Draw(SpriteRender& rd) {
        if (!isSplit) {
            for (auto it : gens)
            {
                it->Draw(rd);
            }
        }
        Bird::Draw(rd);
    }
    ~CBlueBird()
    {
        if (!isSplit)
        {
            for (auto it : gens)
            {
                delete it;
            }
        }
    }

};
class CBombBird:public Bird {
    // 通过 Bird 继承
    void PerformSkill() override {
       //获取当前的位置
        auto trs = this->collider->getTransform();
        //爆炸
        
        //
    };
    void Reset() override {

    };
    void Fly(const glm::vec2& v) override {
    
    };
};
struct MapBlock {
    BlockShape shape;
    BlockMat  mat;
    BlockState state = BlockState::PERFECT;
    float health =100;
    Sprite* sp =0; 
    Collider* collider =0;
    bool destroy = false;
    BlockState getState() {
        if (health >= 90) return BlockState::PERFECT;
        else if (health >= 70) return BlockState::SLIGHT_HURT;
        else if (health >= 40) return BlockState::MODRATE_HURT;
        else {
            if (health < 0)
                destroy = true;
            return BlockState::SERIOUS_HURT;
        }
            

    }
    void Destroy()
    {
        if(sp)
            delete sp;
        if (collider)
            delete collider;

           
    }
    ~MapBlock() {
        Destroy();
    }
    void Update() {
        
        if (collider&& collider->isEnabled()&& !destroy) {
            
            sp->transform = collider->getTransform();

        }
        if(mat!=BlockMat::TNT)
            this->state = getState();
        else {
            if (health < 90)
                destroy = true;
        }
    }
    static BlockMat str2mat(const std::string& mat)
    {
#define X(name,str) if(mat==str) return BlockMat::name;
        MAT_TABLE(X)
#undef X
            throw std::runtime_error("uknow_mat:" + mat);
    }
    static BlockShape str2shape(const std::string& shape)
    {
#define X(name,str) if(shape==str) return BlockShape::name;
        SHAPE_TABLE(X)
            throw std::runtime_error("uknow_shape:" + shape);
#undef X
    }
    static BlockState str2state(const std::string& state) {
#define X(name,str) if(state==str) return BlockState::name;
        STATE_TABLE(X)
            throw std::runtime_error("uknow_state:" + state);
#undef X
    }

    static std::string mat2str(BlockMat mat)
    {
        switch (mat)
        {
#define X(name,str) case BlockMat::name: return str;
            MAT_TABLE(X)
#undef X
        default:
            throw std::runtime_error("uknow_mat:" + mat);
        }
            
    }
    static std::string shape2str(BlockShape shape)
    {
        switch (shape)
        {
#define X(name,str) case BlockShape::name: return str;
            SHAPE_TABLE(X)
#undef X
        default:
            throw std::runtime_error("uknow_shape:" + shape);
        }
    }

    static std::string state2str(BlockState state) {
        switch (state)
        {
#define X(name,str) case BlockState::name: return str;
            STATE_TABLE(X)
#undef X
        default:
            throw std::runtime_error("uknow_state:" + state);
        }
    }

     std::string getSpriteName() {
         return mat2str(mat) + "_" + shape2str(shape) + "_" + state2str(state);
    }

    std::string getResName()
    {
        return mat2str(this->mat) + "_" + shape2str(this->shape) + "_" + state2str(this->state);
        
    }
    static int  toIndex(BlockShape shape, BlockMat mat, BlockState state)
    {
        return mat * BlockShape::SHAPE_COUNT * BlockState::STATE_COUNT + shape * BlockState::STATE_COUNT + state;
    }
    int getIndex() {
        return toIndex(shape, mat, this->state);
    }
};
class BirdFactory {
public:
    //891012
    static Bird* CreateBird(const glm::vec2 pos, BirdType tp, SpriteSheet& sheet)
    {
        Bird* bd = 0;
        if (tp == BirdType::RedBird)
        {
            bd = new CRedBird();
        }
        else if (tp == BirdType::YellowBird)
        {
            bd = new CYellowBird();
        }
        else if (tp == BirdType::EggBird)
        {
            bd = new CEggBird();
            ((CEggBird*)(bd))->spEgg = sheet.CreateSprite("egg.png");
        }
        else if (tp == BirdType::BlueBird)
        {
            bd = new CBlueBird();
        }
        else if (tp == BirdType::MouseBird)
        {
            bd = new CMouseBird();
        }
    
        bd->sp = sheet.CreateSprite(bd->name);
        bd->sp->transform.x = pos.x;
        bd->sp->transform.y = pos.y;
        bd->collider = new BallCollider2D(PhysicWorld::Inst().worldId, pos, 1.0f, 0);
        bd->collider->setEnabled(false);
        bd->collider->enableHitEvent(true);
        bd->collider->setHitCallback([bd](Collider* self, Collider* other, b2ContactHitEvent& hitevent) {bd->onCollide(); });
        bd->collider->setBodyUserData(0);
        b2MassData ms = bd->collider->getMassData();
        ms.mass = 100;
        bd->collider->setMassData(ms);
        return bd;
    }
};

class MyGame :public VulkanEngine
{
    b2WorldId m_worldId;
    SpriteRender spRender;
    PolygonRender polyRender;
    TextRender textRender;
    SpriteSheet bkSheet;
    Bird*  ybird;
    int bird_index = 0;
    
    //Texture blk;
    //Texture ground;
    //Texture sky;
    //Sprite spGround;
    //Sprite spSky;
    SpEditor* editor;
    //MapBlock mbk;
    std::vector<Rect*> blocks;
    int state = 1;
    BallCollider2D* ball;
    SpriteSheet sheet;
    AnimationSprite asp;
    
    //PolyCollider* cpoly;
    //Texture birdTex;
    glm::vec2 center{ 5,15 };
    float speed = 100.0f;
    std::vector<Point> pts;
    std::vector<MapBlock*> scene;
    std::vector<MapBlock*> removeList;
    std::vector<Bird*> birds;
    std::unordered_map<std::string, Texture*> gameTexs;
    ParticleSystem particleSys;

    void SaveScene();
    void CreateBlock(BlockShape shape, BlockMat mat);
    void DeleteBlock(MapBlock* it);
    void LoadScene();
    void handleKey();
    void Explode(const glm::vec2& center, float range, float maxImpulse);
 
    void LoadJson();
    void UserInit() override;
    void UserUpdate(CommandBuffer& cmd, int currentFrame) override;
    void UserClean() override;
    void DrawGUI(CommandBuffer& cmd);

};


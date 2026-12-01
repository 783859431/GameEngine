#include "SpriteSheet.h"
#include "../utils/FileUtils.h"
void SpriteSheet::LoadSheet(Texture* tex, const std::string& jsonPath)
{
    this->tex = tex;
    ParseSplitJson(jsonPath);
}
void SpriteSheet::ParseSplitJson(const std::string& jsonPath)
{
    std::vector<char> fileBuffer;
    FileUtils::GetInst()->Read(jsonPath, fileBuffer);
    cJSON* root = cJSON_Parse(fileBuffer.data());
    cJSON* sptList = cJSON_GetObjectItem(root, "frames");
    int size = cJSON_GetArraySize(sptList);
    for (int i = 0; i < size; i++)
    {
        cJSON* item = cJSON_GetArrayItem(sptList, i);
        cJSON* filename = cJSON_GetObjectItem(item, "filename");
        cJSON* region = cJSON_GetObjectItem(item, "frame");
        cJSON* x = cJSON_GetObjectItem(region, "x");
        cJSON* y = cJSON_GetObjectItem(region, "y");
        cJSON* w = cJSON_GetObjectItem(region, "w");
        cJSON* h = cJSON_GetObjectItem(region, "h");
        std::string name = filename->valuestring;
        splitMap[name] = glm::vec4{ x->valueint, y->valueint, w->valueint, h->valueint };
    }
    cJSON* animationList = cJSON_GetObjectItem(root, "animations");
    if (animationList)
    {
        size  = cJSON_GetArraySize(animationList);
        for (int i = 0; i < size; i++)
        {
            cJSON* item = cJSON_GetArrayItem(animationList, i);
            cJSON* aniName = cJSON_GetObjectItem(item, "name");
            cJSON* frames = cJSON_GetObjectItem(item, "frames");
            cJSON* fps = cJSON_GetObjectItem(item, "fps");
            int fs = cJSON_GetArraySize(frames);
            Animation* animation =  new Animation();
            animation->tex = this->tex;
            animation->fps = fps->valueint;
            for (int j = 0; j < fs; j++)
            {
                cJSON* frame = cJSON_GetArrayItem(frames, j);
                Rect rect;
                if (getSpriteRect(frame->valuestring,rect))
                {
                    animation->animaFrames.push_back(rect);
                }
            }
            AnimationManager::addAnima(aniName->valuestring,animation);
        }
    }
    cJSON_Delete(root);

}


Sprite* SpriteSheet::CreateSprite(const std::string& spName)
{
    auto it = splitMap.find(spName);
    if (it!=splitMap.end())
    {
       Sprite* sp =  new Sprite(this->tex,it->second);
       return sp;
    }
    return nullptr;
}

bool SpriteSheet::getSpriteRect(const std::string name, Rect& rt)
{
    auto it = splitMap.find(name);
    if (it != splitMap.end())
    {
        rt = it->second;
        return true;
    }
    return false;
}


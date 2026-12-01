#pragma once
#include "Texture.h"
#include <string>
#include <unordered_map>
#include <cJSON.h>
#include "Sprite.h"
#include "Animation.h"
class SpriteSheet
{
	
	std::unordered_map<std::string, glm::vec4> splitMap;
	Texture* tex=0;
public:
	
	void LoadSheet(Texture* tex,const std::string& jsonPath);
	void ParseSplitJson(const std::string& jsonPath);
	Sprite* CreateSprite(const std::string& spName);
	bool getSpriteRect(const std::string name, Rect& rt);

};


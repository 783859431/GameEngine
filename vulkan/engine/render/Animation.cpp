#include "Animation.h"
static std::unordered_map<std::string, Animation*> animas;
void AnimationManager::addAnima(const std::string& name, Animation* anima)
{
	animas[name] = anima;
}

Animation* AnimationManager::getAnima(const std::string& name)
{
	auto it = animas.find(name);
	if (it != animas.end())
	{
		return it->second;
	}
	return nullptr;
}

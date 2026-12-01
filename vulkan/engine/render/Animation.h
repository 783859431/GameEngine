#pragma once
#include <vector>
#include <functional>
#include <memory>
#include <string>
#include "Sprite.h"
struct Animation {

	
	Texture* tex;
	std::vector<Rect> animaFrames;
	int fps;
};
class AnimationManager {
public:

	static void addAnima(const std::string& name, Animation* anima);
	static Animation* getAnima(const std::string& name);

	
};
//通过修改精灵图采样位置实现动画效果
class AnimationSprite:public Sprite
{	

	float timeCount =0;
	float frameInterval = 0;
	int  fps = 1;
	bool isLoop = true;
	bool isPause = false;
	bool isEnd = false;


public:
	std::string name;
	Animation* anima;

	int currentFrameIndex = 0;
	std::function<void()> OnAnimationEnd;
	void setFps(float fps) {
		this->fps = fps;
		frameInterval = 1.0 / fps;
	}
	void setPause(bool pause)
	{
		isPause = pause;
	}
	void setLoop(bool loop)
	{
		this->isLoop = loop;
	}
	void setAnimation(Animation* am) {
		
		this->anima = am;
		this->texture = am->tex;
		if(am->animaFrames.size()>0)
			setWH(am->animaFrames[0].w, am->animaFrames[0].h);
		setFps(am->fps);
		currentFrameIndex = 0;
		isEnd = false;
		isPause = false;
		timeCount = 0;
	}
	void setAnimation(const std::string& animaName) {
		Animation* ani = AnimationManager::getAnima(animaName);
		if (ani) 
		{
			setAnimation(ani);
		}
	}
	void update(float dt)
	{
		if (isPause || isEnd) return;
		if (anima->animaFrames.size() == 0)return;
		timeCount += dt;
		if (timeCount > frameInterval)
		{
			timeCount = 0;
		    currentFrameIndex++;
			if (currentFrameIndex == anima->animaFrames.size())
			{
				if (isLoop)
				{
					currentFrameIndex = 0;
				}
				else
				{
					isEnd = true;
					currentFrameIndex--;
					//if (OnAnimationEnd)
					//	OnAnimationEnd();
					//执行某个回调
				}

			}
			this->rawPos = anima->animaFrames[currentFrameIndex];
			
		}
	}

};


#pragma once
#include "Texture.h"
#include "Pipeline.h"
class RenderTexture {
public:
	Texture* tex = 0;
	VkFramebuffer frameBuffer = 0;
	VkRenderPass renderPass = 0;
    Pipeline pipeline;
    VkExtent2D extent;
    VkDescriptorSet imgset;
   // DSetLayout setLayout;
    void init(int w, int h, VkFormat format = VK_FORMAT_R8G8B8A8_UNORM, VkImageUsageFlags flg =
        VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT |
        VK_IMAGE_USAGE_TRANSFER_SRC_BIT |
        VK_IMAGE_USAGE_TRANSFER_DST_BIT |
        VK_IMAGE_USAGE_SAMPLED_BIT);

    void createRenderPass();

    void createFramebuffer(VkRenderPass rp);

    void createPipline();

    void createDesSet();

    VkRenderPassBeginInfo getRenderPassBeginInfo();

    ~RenderTexture() {
        if (tex)
            delete tex;
        if(renderPass)
            vkDestroyRenderPass(Device::getInstance().device, renderPass, nullptr);
        if(frameBuffer)
            vkDestroyFramebuffer(Device::getInstance().device, frameBuffer, nullptr);
  

    }

};
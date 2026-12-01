#include"RenderTexture.h"
#include"Sampler.h"
void RenderTexture::init(int w, int h, VkFormat format, VkImageUsageFlags flg ) {
    tex = new Texture();
    extent.height = h;
    extent.width = w;
    tex->createEmpty(w, h, flg, format);
    tex->createImageView();
    tex->sampler = SamplerManager::getSamper(SamplerType::LinearClamp);
    createRenderPass();
    createFramebuffer(renderPass);
    tex->changeImageLayout(tex->img, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
   // tex->clearImageColor({ 0.0f,0.0f,0.0f,0.0f });
   // tex->changeImageLayout(tex->img, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    createDesSet();


}

void  RenderTexture::createRenderPass() {
    VkAttachmentDescription colorAttachment{};
    colorAttachment.format = tex->format;
    colorAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
    colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    colorAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    colorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    colorAttachment.initialLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    colorAttachment.finalLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

    VkAttachmentReference colorAttachmentRef{};
    colorAttachmentRef.attachment = 0;
    colorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    //引用若干附件，这里只引用了一个颜色附件（image）
    VkSubpassDescription subpass{};
    subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;//图形管线还是计算管线
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments = &colorAttachmentRef;//颜色附件引用，指定了子通道使用哪个附件作为颜色输出，以及该附件的布局。

    VkSubpassDependency dependency{};
    dependency.srcSubpass = VK_SUBPASS_EXTERNAL;//RenderPass 开始前的操作
    dependency.dstSubpass = 0;//RenderPass 结束后的操作
    dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;//等待源执行到颜色附件输出阶段
    dependency.srcAccessMask = 0;//不需要等待任何特定的访问权限，因为我们只关心阶段的完成。
    dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;//使目标停留在颜色附件输出阶段
    dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;//等待目标阶段完成对颜色附件的写入操作，以确保在RenderPass结束后，渲染结果已经正确地写入到附件中。

    VkRenderPassCreateInfo renderPassInfo{};
    renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    renderPassInfo.attachmentCount = 1;
    renderPassInfo.pAttachments = &colorAttachment;
    renderPassInfo.subpassCount = 1;
    renderPassInfo.pSubpasses = &subpass;
    renderPassInfo.dependencyCount = 1;
    renderPassInfo.pDependencies = &dependency;


    Utils::vk_check(vkCreateRenderPass(Device::getInstance().device, &renderPassInfo, nullptr, &renderPass));
}

void  RenderTexture::createFramebuffer(VkRenderPass rp) {
    VkFramebufferCreateInfo framebufferInfo{};
    framebufferInfo.sType =
        VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;

    framebufferInfo.renderPass = rp;
    framebufferInfo.attachmentCount = 1;
    framebufferInfo.pAttachments = &tex->imageView;
    framebufferInfo.width = tex->width;
    framebufferInfo.height = tex->height;
    framebufferInfo.layers = 1;

    vkCreateFramebuffer(
        Device::getInstance().device,
        &framebufferInfo,
        nullptr,
        &frameBuffer
    );
}

void RenderTexture::createPipline()
{
    PipelineConfig cf = PipelineConfig::basic();
    cf.renderPass = this->renderPass;
    cf.setLayouts.push_back(tex->setlayout.layout);
    cf.blend.blendEnable = VK_TRUE;

    cf.blend.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
    cf.blend.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    cf.blend.colorBlendOp = VK_BLEND_OP_ADD;

    cf.blend.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
    cf.blend.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    cf.blend.alphaBlendOp = VK_BLEND_OP_ADD;
    cf.fragShader = Shader::LoadShader("shader/compositeFrag.spv");
    cf.vertShader = Shader::LoadShader("shader/compositeVert.spv");

    pipeline.create(cf);
}

void RenderTexture::createDesSet()
{
    this->imgset =  tex->getSet();

}

VkRenderPassBeginInfo RenderTexture::getRenderPassBeginInfo()
{
    VkRenderPassBeginInfo renderPassInfo{};
    renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    renderPassInfo.renderPass = this->renderPass;//swapchain.renderPass;
    renderPassInfo.framebuffer = this->frameBuffer; //swapchain.getFrameBuffer(imageIndex);
    renderPassInfo.renderArea.offset = { 0, 0 };
    renderPassInfo.renderArea.extent = this->extent;
    return renderPassInfo;
}

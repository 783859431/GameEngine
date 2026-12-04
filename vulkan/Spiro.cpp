#include "Spiro.h"

void Spiro::UserInit()
{

	renderTexure.init(swapchain.getExtent().width, swapchain.getExtent().height, swapchain.swapChainImageFormat);
	renderTexure.createPipline();
	c1.rad = 3;
	c1.c = { 20,15 };
	c2.rad = 5;
	c2.c = { 20,15 };
	ro = 5;
	theta = 0;
	speed = 180;
	start = true;
	c1Color = { 1.0f,0.0f,0.0f,1.0f };
	c2Color = { 0.0f,0.0f,1.0f,1.0f };
	lineColor = {0.0f,1.0f,0.0f,1.0f};
	render.init(this->swapchain.renderPass);
	Imgui_init(
		glWindow::getInstance().getGLFWwindow(),
		Device::getInstance().ins,
		Device::getInstance().gpu,
		Device::getInstance().device,
		Device::getInstance().indices.graphicsFamily.value(),
		Device::getInstance().graphicsQueue,
		NULL,
		PoolManager::inst().pools[0]->setsPool,
		swapchain.getImageCount(),
		swapchain.getImageCount(),
		swapchain.renderPass);
	 px = c1.c.x + ro;
	 py = c1.c.y ;
}



void Spiro::UserUpdate(CommandBuffer& cmd, int currentFrame)
{
	float delta_r = c2.rad - c1.rad;
	float rdi = glm::radians(theta);
	float xc = delta_r * glm::cos(rdi);
	float yc = delta_r * glm::sin(rdi);
	c1.c.x = c2.c.x + xc;
	c1.c.y = c2.c.y + yc;
	float px1 = c1.c.x + ro * glm::cos(delta_r / c1.rad * rdi);
	float py1 = c1.c.y - ro * glm::sin(delta_r / c1.rad * rdi);
	if (start) {
		theta += speed * this->dt;
	}

	render.drawSolidCircle({px,py,1.0f,0.0f },0.3f,{1.0f,0.0f,0.0f,1.0f});
	auto info = renderTexure.getRenderPassBeginInfo();
	cmd.beginRenderPass(info);
	if(start)
		render.drawLine({ px,py }, { px1,py1 },lineColor);
	px = px1;
	py = py1;
	int offset = render.flushLines(cmd,currentFrame);
	cmd.endRenderPass();

	VkClearValue clearColor= { {{0.0f, 0.0f, 0.0f, 0.0f}} };
	auto renderPassInfo2 = swapchain.getRenderPassBeginInfo(clearColor);
	cmd.beginRenderPass(renderPassInfo2);
	cmd.bindPipeLine(renderTexure.pipeline.get());
	cmd.bindSets(renderTexure.pipeline.getLayout(), &renderTexure.imgset, 1);
	cmd.draw(6); 
	//
	//
	//
	int cf = render.flushSolidCircles(cmd,currentFrame,0);
	if(show1)
		render.drawCircle({ c1.c.x,c1.c.y,1.0f,0.0f }, c1.rad, c1Color);
	if(show2)
		render.drawCircle({ c2.c.x,c2.c.y,1.0f,0.0f }, c2.rad, c2Color);
	if(showRo)
		render.drawLine({ c1.c.x,c1.c.y }, { px1,py1 }, { 0.0f,1.0f,0.0f,1.0f });
	render.flushLines(cmd, currentFrame,offset);

	render.flushCircles(cmd, currentFrame,cf);
	DrawUI(cmd);
	cmd.endRenderPass();
}



void Spiro::UserClean()
{
	ImGui_ImplVulkan_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();

}



void Spiro::DrawUI(CommandBuffer& cmd)
{
	ImGui_ImplVulkan_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();
	ImGui::Begin("Console");      // Create a window called "Hello, world!" and append into it.
	ImGui::SliderFloat("len", &ro, 1.0f, 15.0f);
	ImGui::SliderFloat("speed", &speed, 20.0f, 360.0f);
	ImGui::SliderFloat("circle1", &c1.rad, 1.0f, 20.0f); 
	
	ImGui::SliderFloat("circle2", &c2.rad, 1.0f, 20.0f);
	
	//ImGui::ColorEdit4("c1Color",   (float*)&c1Color);
	//ImGui::ColorEdit4("c2Color",   (float*)&c2Color);
	ImGui::InputFloat2("c2Position", (float*)&c2.c);
	ImGui::ColorEdit4("lineColor", (float*)&lineColor);
	ImGui::Checkbox("showLine",&showRo);ImGui::SameLine();
	ImGui::Checkbox("showCircle1", &show1); ImGui::SameLine();
	ImGui::Checkbox("showCircle2", &show2);
	//ImGui::TreeNode("hello");
	if (ImGui::Button("Clear")) 
	{
		this->renderTexure.tex->changeImageLayout(this->renderTexure.tex->img,
			VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, 
			VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
		this->renderTexure.tex->clearImageColor({0.0f,0.0f, 0.0f, 0.0f});
		this->renderTexure.tex->changeImageLayout(this->renderTexure.tex->img,  
			VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
			VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
	}
	ImGui::Checkbox("Start", &start);
	ImGui::End();
	ImGui::EndFrame();
	ImGui::Render();
	ImDrawData* draw_data = ImGui::GetDrawData();
	const bool is_minimized = (draw_data->DisplaySize.x <= 0.0f || draw_data->DisplaySize.y <= 0.0f);
	ImGui_ImplVulkan_RenderDrawData(draw_data, cmd.m_command);

}

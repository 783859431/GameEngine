#pragma once
#include "vulkan/vulkan.h"
#include <vector>
#include <optional>
#include "GLFW/glfw3.h"
#include <algorithm>

//class Texture;
struct SwapChainSupportDetails {
	VkSurfaceCapabilitiesKHR capabilities;
	std::vector<VkSurfaceFormatKHR> formats;
	std::vector<VkPresentModeKHR> presentModes;
};

class SwapChain
{
	VkDevice device = 0;
	VkSwapchainKHR swapChain =0;
	//多块画布
	std::vector<VkImage> swapChainImages;
	//Texture preTex;
	std::vector<VkImageView> swapChainImageViews;
	//同步对象
	std::vector<VkSemaphore> imageAvailableSemaphores;
	std::vector<VkSemaphore> renderFinishedSemaphores;
	std::vector<VkFence> inFlightFences;
	std::vector<VkFence> imagesInFlight;
	

	VkFormat swapChainDepthFormat;
	VkExtent2D swapChainExtent = {0};

	std::vector<VkFramebuffer> swapChainFramebuffers;
	//VkFramebuffer offscreenBuffer;
public:
	uint32_t imageIndex = 0;
	VkRenderPass renderPass =0;
	VkFormat swapChainImageFormat;
	//VkRenderPass offScreenPass = 0;
	VkSwapchainKHR getSwapchain() 
	{
		return swapChain;
	}
	void init();
	void createSwapChain();
	void createImageViews();
	void createDepthResources();
	void createRenderPass();
	//void createOffScreenPass();
	void createFramebuffers();
	void createSyncObjects();
	void recreateSwapchain();
	void clean();
	void cleanUpSwapchain();
	VkRenderPassBeginInfo getRenderPassBeginInfo(VkClearValue clearColor);
	uint32_t getImageCount() {
		return swapChainImages.size();
	}
	VkFramebuffer getFrameBuffer() { return swapChainFramebuffers[imageIndex]; }
	VkImageView getImageView() { return swapChainImageViews[imageIndex]; }
	VkExtent2D getExtent() {
		return swapChainExtent;
	}
	static SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice device, VkSurfaceKHR surface);
	static VkPresentModeKHR chooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes);
	static VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities, GLFWwindow* window);
	static VkSurfaceFormatKHR chooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availableFormats);
	VkResult acquireNextImage(uint32_t* imgIndex);
	VkResult submitCmd(VkCommandBuffer* buffers,uint32_t cmdCount, uint32_t* imageIndex);
	int currentFrame = 0;
};


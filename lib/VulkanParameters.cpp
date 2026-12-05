#include "vulkan_graphix/VulkanParameters.h"

#include <vulkan/vulkan_core.h>

namespace vulkan_graphix {

// ************************************************************ //
// QueueParameters                                              //
//                                                              //
// Vulkan Queue's parameters container class                    //
// ************************************************************ //
QueueParameters::QueueParameters() :
    m_vk_queue(VK_NULL_HANDLE),
    m_family_index(0) {}

const VkQueue& QueueParameters::getVkQueue() const { return m_vk_queue; }

VkQueue& QueueParameters::getVkQueue() { return m_vk_queue; }
void QueueParameters::setVkQueue(const VkQueue& vk_queue) {
  m_vk_queue = vk_queue;
}

std::uint32_t QueueParameters::getFamilyIndex() const {
  return m_family_index;
}
void QueueParameters::setFamilyIndex(const std::uint32_t family_index) {
  m_family_index = family_index;
}

// ************************************************************ //
// ImageParameters                                              //
//                                                              //
// Vulkan Image's parameters container class                    //
// ************************************************************ //
ImageParameters::ImageParameters() :
    m_vk_image(VK_NULL_HANDLE),
    m_vk_image_view(VK_NULL_HANDLE),
    m_vk_sampler(VK_NULL_HANDLE),
    m_vk_device_memory(VK_NULL_HANDLE) {}

const VkImage& ImageParameters::getVkImage() const { return m_vk_image; }
void ImageParameters::setVkImage(const VkImage& other) { m_vk_image = other; }

const VkImageView& ImageParameters::getVkImageView() const {
  return m_vk_image_view;
}

VkImageView& ImageParameters::getVkImageView() { return m_vk_image_view; }
void ImageParameters::setVkImageView(const VkImageView& other) {
  m_vk_image_view = other;
}

const VkSampler& ImageParameters::getVkSampler() const { return m_vk_sampler; }
void ImageParameters::setVkSampler(const VkSampler& other) {
  m_vk_sampler = other;
}

const VkDeviceMemory& ImageParameters::getVkDeviceMemory() const {
  return m_vk_device_memory;
}
void ImageParameters::setVkDeviceMemory(const VkDeviceMemory& other) {
  m_vk_device_memory = other;
}

// ************************************************************ //
// BufferParameters                                             //
//                                                              //
// Vulkan Buffer's parameters container class                   //
// ************************************************************ //
BufferParameters::BufferParameters() :
    m_vk_buffer(VK_NULL_HANDLE),
    m_vk_device_memory(VK_NULL_HANDLE),
    m_size(0) {}

const VkBuffer& BufferParameters::getVkBuffer() const { return m_vk_buffer; }
void BufferParameters::setVkBuffer(const VkBuffer& other) {
  m_vk_buffer = other;
}

const VkDeviceMemory& BufferParameters::getVkDeviceMemory() const {
  return m_vk_device_memory;
}
void BufferParameters::setVkDeviceMemory(const VkDeviceMemory& other) {
  m_vk_device_memory = other;
}

std::uint32_t BufferParameters::getSize() const { return m_size; }
void BufferParameters::setSize(const std::uint32_t size) { m_size = size; }

// ************************************************************ //
// DescriptorParameters                                         //
//                                                              //
// Container class for descriptor related resources             //
// ************************************************************ //
DescriptorSetParameters::DescriptorSetParameters() :
    m_vk_descriptor_pool(VK_NULL_HANDLE),
    m_vk_descriptor_set_layout(VK_NULL_HANDLE),
    m_vk_descriptor_set(VK_NULL_HANDLE) {}

const VkDescriptorPool& DescriptorSetParameters::getVkDescriptorPool() const {
  return m_vk_descriptor_pool;
}
void DescriptorSetParameters::setVkDescriptorPool(
    const VkDescriptorPool& other) {
  m_vk_descriptor_pool = other;
}

const VkDescriptorSetLayout&
DescriptorSetParameters::getVkDescriptorSetLayout() const {
  return m_vk_descriptor_set_layout;
}
void DescriptorSetParameters::setVkDescriptorSetLayout(
    const VkDescriptorSetLayout& other) {
  m_vk_descriptor_set_layout = other;
}

const VkDescriptorSet& DescriptorSetParameters::getVkDescriptorSet() const {
  return m_vk_descriptor_set;
}
void DescriptorSetParameters::setVkDescriptorSet(
    const VkDescriptorSet& other) {
  m_vk_descriptor_set = other;
}

// ************************************************************ //
// RenderingResourceParameters                                  //
//                                                              //
// Container class for the resources used during a single frame //
// ************************************************************ //
RenderingResourceParameters::RenderingResourceParameters() :
    m_vk_framebuffer(VK_NULL_HANDLE),
    m_vk_command_buffer(VK_NULL_HANDLE),
    m_image_available_vk_semaphore(VK_NULL_HANDLE),
    m_vk_fence(VK_NULL_HANDLE) {}

const VkFramebuffer& RenderingResourceParameters::getVkFramebuffer() const {
  return m_vk_framebuffer;
}
VkFramebuffer& RenderingResourceParameters::getVkFramebuffer() {
  return m_vk_framebuffer;
}
void RenderingResourceParameters::setVkFramebuffer(
    const VkFramebuffer& vk_framebuffer) {
  m_vk_framebuffer = vk_framebuffer;
}

const VkCommandBuffer& RenderingResourceParameters::getVkCommandBuffer()
    const {
  return m_vk_command_buffer;
}
VkCommandBuffer& RenderingResourceParameters::getVkCommandBuffer() {
  return m_vk_command_buffer;
}
void RenderingResourceParameters::setVkCommandBuffer(
    const VkCommandBuffer& vk_command_buffer) {
  m_vk_command_buffer = vk_command_buffer;
}

const VkSemaphore& RenderingResourceParameters::getImageAvailableVkSemaphore()
    const {
  return m_image_available_vk_semaphore;
}
VkSemaphore& RenderingResourceParameters::getImageAvailableVkSemaphore() {
  return m_image_available_vk_semaphore;
}
void RenderingResourceParameters::setImageAvailableVkSemaphore(
    const VkSemaphore& vk_semaphore) {
  m_image_available_vk_semaphore = vk_semaphore;
}

const VkFence& RenderingResourceParameters::getVkFence() const {
  return m_vk_fence;
}
VkFence& RenderingResourceParameters::getVkFence() { return m_vk_fence; }
void RenderingResourceParameters::setVkFence(const VkFence& vk_fence) {
  m_vk_fence = vk_fence;
}

// ************************************************************ //
// SwapChainParameters                                          //
//                                                              //
// Vulkan SwapChain's parameters container class                //
// ************************************************************ //
SwapChainParameters::SwapChainParameters() :
    m_vk_swapchain_khr(VK_NULL_HANDLE),
    m_vk_format(VK_FORMAT_UNDEFINED),
    m_vk_extent_2d() {}

const VkSwapchainKHR& SwapChainParameters::getVkSwapchainKhr() const {
  return m_vk_swapchain_khr;
}

VkSwapchainKHR& SwapChainParameters::getVkSwapchainKhr() {
  return m_vk_swapchain_khr;
}
void SwapChainParameters::setVkSwapchainKhr(const VkSwapchainKHR& other) {
  m_vk_swapchain_khr = other;
}

const VkFormat& SwapChainParameters::getVkFormat() const {
  return m_vk_format;
}
void SwapChainParameters::setVkFormat(VkFormat& other) { m_vk_format = other; }

const std::vector<ImageParameters>& SwapChainParameters::getImageParameters()
    const {
  return m_image_parameters;
}

std::vector<ImageParameters>& SwapChainParameters::getImageParameters() {
  return m_image_parameters;
}
void SwapChainParameters::setImageParameters(
    const std::vector<ImageParameters>& other) {
  m_image_parameters = other;
}

const VkExtent2D& SwapChainParameters::getVkExtent2d() const {
  return m_vk_extent_2d;
}
void SwapChainParameters::setVkExtent2d(VkExtent2D& other) {
  m_vk_extent_2d = other;
}

// ************************************************************ //
// TutorialBaseParameters                                       //
//                                                              //
// General Vulkan parameters' container class                   //
// ************************************************************ //
TutorialBaseParameters::TutorialBaseParameters() :
    m_vk_instance(VK_NULL_HANDLE),
    m_vk_physical_device(VK_NULL_HANDLE),
    m_vk_device(VK_NULL_HANDLE),
    m_vk_surface_khr(VK_NULL_HANDLE) {}

const VkInstance& TutorialBaseParameters::getVkInstance() const {
  return m_vk_instance;
}

VkInstance& TutorialBaseParameters::getVkInstance() { return m_vk_instance; }
void TutorialBaseParameters::setVkInstance(const VkInstance& other) {
  m_vk_instance = other;
}

const VkPhysicalDevice& TutorialBaseParameters::getVkPhysicalDevice() const {
  return m_vk_physical_device;
}

VkPhysicalDevice& TutorialBaseParameters::getVkPhysicalDevice() {
  return m_vk_physical_device;
}
void TutorialBaseParameters::setVkPhysicalDevice(
    const VkPhysicalDevice& other) {
  m_vk_physical_device = other;
}

const VkDevice& TutorialBaseParameters::getVkDevice() const {
  return m_vk_device;
}

VkDevice& TutorialBaseParameters::getVkDevice() { return m_vk_device; }
void TutorialBaseParameters::setVkDevice(const VkDevice& other) {
  m_vk_device = other;
}

const QueueParameters& TutorialBaseParameters::getGraphicsQueueParameters()
    const {
  return m_graphics_queue_parameters;
}

QueueParameters& TutorialBaseParameters::getGraphicsQueueParameters() {
  return m_graphics_queue_parameters;
}
void TutorialBaseParameters::setGraphicsQueueParameters(
    const QueueParameters& other) {
  m_graphics_queue_parameters = other;
}

const QueueParameters& TutorialBaseParameters::getPresentQueueParameters()
    const {
  return m_present_queue_parameters;
}

QueueParameters& TutorialBaseParameters::getPresentQueueParameters() {
  return m_present_queue_parameters;
}
void TutorialBaseParameters::setPresentQueueParameters(
    const QueueParameters& other) {
  m_present_queue_parameters = other;
}

const VkSurfaceKHR& TutorialBaseParameters::getVkSurfaceKhr() const {
  return m_vk_surface_khr;
}

VkSurfaceKHR& TutorialBaseParameters::getVkSurfaceKhr() {
  return m_vk_surface_khr;
}
void TutorialBaseParameters::setVkSurfaceKhr(const VkSurfaceKHR& other) {
  m_vk_surface_khr = other;
}

const SwapChainParameters& TutorialBaseParameters::getSwapchainParameters()
    const {
  return m_swapchain_parameters;
}

SwapChainParameters& TutorialBaseParameters::getSwapchainParameters() {
  return m_swapchain_parameters;
}
void TutorialBaseParameters::setSwapchainParameters(
    const SwapChainParameters& other) {
  m_swapchain_parameters = other;
}

const VkDebugUtilsMessengerEXT&
TutorialBaseParameters::getVkDebugUtilsMessenger() const {
  return m_vk_debug_utils_messenger;
}
VkDebugUtilsMessengerEXT& TutorialBaseParameters::getVkDebugUtilsMessenger() {
  return m_vk_debug_utils_messenger;
}
void TutorialBaseParameters::setVkDebugUtilsMessenger(
    const VkDebugUtilsMessengerEXT& vk_debug_utils_messenger) {
  m_vk_debug_utils_messenger = vk_debug_utils_messenger;
}

}  // namespace vulkan_graphix

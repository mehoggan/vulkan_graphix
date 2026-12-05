#include "vulkan_graphix/HeadlessSurfaceProvider.h"

#include "vulkan_graphix/VulkanFunctions.h"

namespace vulkan_graphix {

HeadlessSurfaceProvider::HeadlessSurfaceProvider(VkExtent2D extent) :
    m_extent(extent) {}

std::vector<const char*> HeadlessSurfaceProvider::requiredInstanceExtensions()
    const {
  return {
      VK_KHR_SURFACE_EXTENSION_NAME, VK_EXT_HEADLESS_SURFACE_EXTENSION_NAME};
}

bool HeadlessSurfaceProvider::createSurface(
    VkInstance instance, VkSurfaceKHR* surface) {
  auto create_surface = reinterpret_cast<PFN_vkCreateHeadlessSurfaceEXT>(
      vkGetInstanceProcAddr(instance, "vkCreateHeadlessSurfaceEXT"));
  if (create_surface == nullptr) {
    return false;
  }
  const VkHeadlessSurfaceCreateInfoEXT create_info = {
      .sType = VK_STRUCTURE_TYPE_HEADLESS_SURFACE_CREATE_INFO_EXT,
      .pNext = nullptr,
      .flags = 0};
  VkSurfaceKHR created = VK_NULL_HANDLE;
  if (create_surface(instance, &create_info, nullptr, &created) !=
      VK_SUCCESS) {
    return false;
  }
  *surface = created;
  return true;
}

VkExtent2D HeadlessSurfaceProvider::drawableExtent() const { return m_extent; }

}  // namespace vulkan_graphix

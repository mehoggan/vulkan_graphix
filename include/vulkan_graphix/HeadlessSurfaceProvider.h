#ifndef VULKAN_GRAPHIX_HEADLESSSURFACEPROVIDER_H
#define VULKAN_GRAPHIX_HEADLESSSURFACEPROVIDER_H

// SurfaceProvider with no window system at all: a VK_EXT_headless_surface of
// a fixed size. A host built on it needs no display server, so renderer
// tests (and offscreen tools) run without Xvfb. Like every provider, it
// includes no window-system header.

#include "vulkan_graphix/SurfaceProvider.h"

namespace vulkan_graphix {

class HeadlessSurfaceProvider : public SurfaceProvider {
public:
  // A headless surface reports no size of its own, so this is the swapchain
  // size.
  explicit HeadlessSurfaceProvider(VkExtent2D extent);

  std::vector<const char*> requiredInstanceExtensions() const override;
  // Resolves vkCreateHeadlessSurfaceEXT through vkGetInstanceProcAddr; false
  // when the instance was not created with the extension (see above).
  bool createSurface(VkInstance instance, VkSurfaceKHR* surface) override;
  VkExtent2D drawableExtent() const override;

private:
  VkExtent2D m_extent;
};

}  // namespace vulkan_graphix

#endif  // VULKAN_GRAPHIX_HEADLESSSURFACEPROVIDER_H

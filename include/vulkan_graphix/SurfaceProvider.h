#ifndef VULKAN_GRAPHIX_SURFACEPROVIDER_H
#define VULKAN_GRAPHIX_SURFACEPROVIDER_H

// The one thing Vulkan bring-up needs from a window system: a way to turn
// that system's window into a VkSurfaceKHR. Everything else in bring-up
// (instance, device, queues, swapchain) is window-system neutral and lives
// behind this interface's three questions:
//
//   1. Which instance extensions does the window system need?
//   2. Given the instance, create the surface.
//   3. How many pixels is the drawable?
//
// XlibSurfaceProvider (XlibSurfaceProvider.h) is the X11 implementation the
// tutorials use. A Qt, Wayland, or headless host supplies its own, without
// this header - or anything below it - including a window-system header.

#include <vulkan/vulkan.h>

#include <vector>

namespace vulkan_graphix {

class SurfaceProvider {
public:
  virtual ~SurfaceProvider() = default;

  // Instance extensions the window system needs, VK_KHR_surface included.
  // The names must outlive the call (string literals or macros).
  virtual std::vector<const char*> requiredInstanceExtensions() const = 0;

  // Creates the presentation surface for instance. Returns false on
  // failure, leaving *surface untouched.
  virtual bool createSurface(VkInstance instance, VkSurfaceKHR* surface) = 0;

  // The drawable's size in pixels (not logical units: a high-DPI window
  // reports its device pixels). Used for the swapchain when the surface
  // itself reports no fixed size, as Wayland surfaces don't. {0, 0} means
  // unknown or minimized.
  virtual VkExtent2D drawableExtent() const = 0;
};

}  // namespace vulkan_graphix

#endif  // VULKAN_GRAPHIX_SURFACEPROVIDER_H

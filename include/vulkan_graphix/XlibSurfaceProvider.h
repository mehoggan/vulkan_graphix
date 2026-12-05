#ifndef VULKAN_GRAPHIX_XLIBSURFACEPROVIDER_H
#define VULKAN_GRAPHIX_XLIBSURFACEPROVIDER_H

// SurfaceProvider for an Xlib window - what every tutorial and vulkan_earth
// present to. This header includes X11; hosts that are not X11 programs
// include SurfaceProvider.h instead.

#include "vulkan_graphix/OperatingSystem.h"
#include "vulkan_graphix/SurfaceProvider.h"

namespace vulkan_graphix {

class XlibSurfaceProvider : public SurfaceProvider {
public:
  // Reads *window_parameters each time it is asked, never a copy, so
  // whoever owns the parameters may fill them in after the provider
  // exists (TutorialBase's tests do). Must outlive the provider.
  explicit XlibSurfaceProvider(os::WindowParameters* window_parameters);

  std::vector<const char*> requiredInstanceExtensions() const override;
  bool createSurface(VkInstance instance, VkSurfaceKHR* surface) override;
  VkExtent2D drawableExtent() const override;

private:
  os::WindowParameters* m_window_parameters;
};

}  // namespace vulkan_graphix

#endif  // VULKAN_GRAPHIX_XLIBSURFACEPROVIDER_H

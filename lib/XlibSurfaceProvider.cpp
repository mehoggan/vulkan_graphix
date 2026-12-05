#include "vulkan_graphix/XlibSurfaceProvider.h"

#include <X11/Xlib.h>
#include <vulkan/vulkan_xlib.h>

namespace vulkan_graphix {

XlibSurfaceProvider::XlibSurfaceProvider(
    os::WindowParameters* window_parameters) :
    m_window_parameters(window_parameters) {}

std::vector<const char*> XlibSurfaceProvider::requiredInstanceExtensions()
    const {
  return {VK_KHR_SURFACE_EXTENSION_NAME, VK_KHR_XLIB_SURFACE_EXTENSION_NAME};
}

bool XlibSurfaceProvider::createSurface(
    VkInstance instance, VkSurfaceKHR* surface) {
  const VkXlibSurfaceCreateInfoKHR create_info = {
      .sType = VK_STRUCTURE_TYPE_XLIB_SURFACE_CREATE_INFO_KHR,
      .pNext = nullptr,
      .flags = 0,
      .dpy = m_window_parameters->getDisplayPtr(),
      .window = m_window_parameters->getWindowHandle()};
  VkSurfaceKHR created = VK_NULL_HANDLE;
  if (vkCreateXlibSurfaceKHR(instance, &create_info, nullptr, &created) !=
      VK_SUCCESS) {
    return false;
  }
  *surface = created;
  return true;
}

VkExtent2D XlibSurfaceProvider::drawableExtent() const {
  Display* display = m_window_parameters->getDisplayPtr();
  const ::Window handle = m_window_parameters->getWindowHandle();
  if (display == nullptr || handle == 0) {
    return {0, 0};
  }
  XWindowAttributes attributes;
  if (XGetWindowAttributes(display, handle, &attributes) == 0) {
    return {0, 0};
  }
  return {
      static_cast<std::uint32_t>(attributes.width),
      static_cast<std::uint32_t>(attributes.height)};
}

}  // namespace vulkan_graphix

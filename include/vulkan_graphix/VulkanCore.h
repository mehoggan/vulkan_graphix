#ifndef VULKAN_GRAPHIX_VULKANCORE_H
#define VULKAN_GRAPHIX_VULKANCORE_H

// The window-system-neutral half of Vulkan bring-up: loading the library,
// the instance, the device and its queues, and the swapchain. Everything
// that depends on a window system arrives through a SurfaceProvider, so a
// host that is not an X11 program (a Qt window, a headless test) derives
// from this and includes no X11. TutorialBase is this plus the X11 window
// plumbing the tutorials use.
//
// A host supplies two hooks, called when the swapchain is rebuilt:
// childClear() must free everything tied to the old swapchain's images, and
// childOnWindowSizeChanged() recreates it for the new ones.

#include <vulkan/vulkan.h>

#include <atomic>
#include <cstdint>
#include <memory>
#include <vector>

#include "vulkan_graphix/LoggedClass.hpp"
#include "vulkan_graphix/SurfaceProvider.h"
#include "vulkan_graphix/VulkanParameters.h"

namespace vulkan_graphix {

class VulkanCore : public LoggedClass<VulkanCore> {
public:
  VulkanCore();
  ~VulkanCore() override;

  // Brings Vulkan up presenting to whatever window system provider wraps.
  // VulkanCore takes ownership.
  bool prepareVulkan(std::unique_ptr<SurfaceProvider> provider);

  // The host's window changed size (or the swapchain went out of date):
  // rebuilds the swapchain, calling childClear() first and
  // childOnWindowSizeChanged() after.
  bool onWindowSizeChanged();

  // False until the swapchain exists, and while the window has no size
  // (minimized).
  bool swapchainReady() const;

  const VkPhysicalDevice& getVkPhysicalDevice() const;
  VkPhysicalDevice& getVkPhysicalDevice();
  const VkDevice& getVkDevice() const;
  VkDevice& getVkDevice();

  const QueueParameters& getGraphicsQueueParameters() const;
  const QueueParameters& getPresentQueueParameters() const;

  const SwapChainParameters& getSwapchainParameters() const;

protected:
  bool loadVulkanLibrary();
  bool loadExportedEntryPoints();
  bool loadGlobalLevelEntryPoints();
  bool createInstance();
  bool loadInstanceLevelEntryPoints();
  bool createPresentationSurface();
  bool createDevice();
  bool checkPhysicalDeviceProperties(
      VkPhysicalDevice physical_device,
      std::uint32_t& graphics_queue_family_index,
      std::uint32_t& present_queue_family_index);
  bool loadDeviceLevelEntryPoints();
  bool getDeviceQueue();
  bool createSwapChain();
  bool createSwapChainImageViews();

  bool checkExtensionAvailability(
      const char* extension_name,
      const std::vector<VkExtensionProperties>& available_extensions);
  std::uint32_t getSwapChainNumImages(
      VkSurfaceCapabilitiesKHR& surface_capabilities);
  VkSurfaceFormatKHR getSwapChainFormat(
      std::vector<VkSurfaceFormatKHR>& surface_formats);
  VkExtent2D getSwapChainExtent(
      VkSurfaceCapabilitiesKHR& surface_capabilities);
  VkImageUsageFlags getSwapChainUsageFlags(
      VkSurfaceCapabilitiesKHR& surface_capabilities);
  VkSurfaceTransformFlagBitsKHR getSwapChainTransform(
      VkSurfaceCapabilitiesKHR& surface_capabilities);
  VkPresentModeKHR getSwapChainPresentMode(
      std::vector<VkPresentModeKHR>& present_modes);

  bool checkValidationLayerSupport() const;
  bool setupDebugMessenger();
  bool destroyDebugMessenger();

  virtual bool childOnWindowSizeChanged() = 0;
  virtual void childClear() = 0;

  // The provider bring-up asks for instance extensions, the surface, and
  // the drawable size: the one installed by prepareVulkan(provider) or
  // setSurfaceProvider(), else defaultSurfaceProvider().
  SurfaceProvider& surfaceProvider();
  // Replaces the installed provider; exposed so the individual bring-up
  // steps can be driven against a fake.
  void setSurfaceProvider(std::unique_ptr<SurfaceProvider> provider);
  // What to use when no provider was installed. The core's own is inert
  // (no extensions, no surface); TutorialBase answers with its X11 one.
  virtual SurfaceProvider& defaultSurfaceProvider();

  void* m_vulkan_library_handle;
  TutorialBaseParameters m_vulkan_common_parameters;
  std::atomic<bool> m_enable_vk_debug;

private:
  bool bringUpVulkan();

  std::unique_ptr<SurfaceProvider> m_surface_provider;
  bool m_swapchain_ready;
};

}  // namespace vulkan_graphix

#endif  // VULKAN_GRAPHIX_VULKANCORE_H

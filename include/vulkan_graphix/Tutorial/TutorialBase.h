#ifndef VULKAN_GRAPHIX_TUTORIAL_TUTORIALBASE_H
#define VULKAN_GRAPHIX_TUTORIAL_TUTORIALBASE_H

#include <atomic>
#include <cstdint>
#include <vector>

#include <vulkan/vulkan.h>

#include "vulkan_graphix/LoggedClass.hpp"
#include "vulkan_graphix/OperatingSystem.h"
#include "vulkan_graphix/VulkanParameters.h"

namespace vulkan_graphix {

// ************************************************************ //
// TutorialBase                                                 //
//                                                              //
// Base class for Vulkan more advanced tutorial classes         //
// ************************************************************ //
class TutorialBase : public os::ProjectBase, public LoggedClass<TutorialBase> {
public:
  TutorialBase();
  ~TutorialBase() override;

  bool prepareVulkan(os::WindowParameters parameters);
  bool onWindowSizeChanged() override;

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

  os::LibraryHandle m_vulkan_library_handle;
  os::WindowParameters m_window_parameters;
  TutorialBaseParameters m_vulkan_common_parameters;
  std::atomic<bool> m_enable_vk_debug;
};

}  // namespace vulkan_graphix

#endif  // VULKAN_GRAPHIX_TUTORIAL_TUTORIALBASE_H

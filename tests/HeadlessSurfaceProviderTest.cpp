// HeadlessSurfaceProvider: the extension list and size are plain unit tests;
// the last test brings a VulkanCore up through a real headless surface and
// swapchain, with no X11 window or display server involved. That last test
// is the only one touching libvulkan.so.1 (one dlopen per process, see
// SurfaceProviderTest.cpp), and it must not be skipped: a headless surface
// is exactly what a display-less CI machine can always provide.

#include <cstdint>
#include <memory>
#include <vector>

#include <gtest/gtest.h>

#include "vulkan_graphix/HeadlessSurfaceProvider.h"
#include "vulkan_graphix/VulkanCore.h"

namespace {

class HeadlessHost : public vulkan_graphix::VulkanCore {
public:
  bool childOnWindowSizeChanged() override { return true; }
  void childClear() override {}
};

}  // namespace

TEST(HeadlessSurfaceProviderTest, NamesTheSurfaceAndHeadlessExtensions) {
  vulkan_graphix::HeadlessSurfaceProvider provider({640, 480});

  const std::vector<const char*> extensions =
      provider.requiredInstanceExtensions();

  ASSERT_EQ(extensions.size(), 2u);
  EXPECT_STREQ(extensions[0], "VK_KHR_surface");
  EXPECT_STREQ(extensions[1], "VK_EXT_headless_surface");
}

TEST(HeadlessSurfaceProviderTest, ReportsTheSizeItWasGiven) {
  vulkan_graphix::HeadlessSurfaceProvider provider({1024, 768});

  const VkExtent2D extent = provider.drawableExtent();

  EXPECT_EQ(extent.width, 1024u);
  EXPECT_EQ(extent.height, 768u);
}

TEST(HeadlessSurfaceProviderTest, BringsACoreUpToASwapchainWithoutADisplay) {
  HeadlessHost host;

  const bool prepared = host.prepareVulkan(
      std::make_unique<vulkan_graphix::HeadlessSurfaceProvider>(
          VkExtent2D{800, 600}));

  ASSERT_TRUE(prepared);
  EXPECT_TRUE(host.swapchainReady());
  const VkExtent2D extent = host.getSwapchainParameters().getVkExtent2d();
  EXPECT_EQ(extent.width, 800u);
  EXPECT_EQ(extent.height, 600u);
  EXPECT_FALSE(host.getSwapchainParameters().getImageParameters().empty());
}

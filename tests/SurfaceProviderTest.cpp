// Exercises the SurfaceProvider seam TutorialBase's bring-up goes through:
// where the instance extensions, the surface, and the fallback swapchain
// size come from. A fake provider stands in for a non-X11 window system
// (what a Qt host supplies), proving TutorialBase asks the provider rather
// than assuming Xlib; XlibSurfaceProvider is checked directly.
//
// Only one test here touches libvulkan.so.1 (SurfaceProviderIsAskedForInstance
// Extensions): repeated dlopen()/dlclose() of the Vulkan driver in one
// process is a known source of heap corruption in some drivers (see
// TutorialBaseFaultInjectionCommon.h), so this binary does it once.

#include <cstdint>
#include <memory>
#include <vector>

#include <gtest/gtest.h>

#include "vulkan_graphix/OperatingSystem.h"
#include "vulkan_graphix/Tutorial/TutorialBase.h"
#include "vulkan_graphix/VulkanCore.h"
#include "vulkan_graphix/XlibSurfaceProvider.h"

namespace {

// What the fake provider was asked, kept outside it because TutorialBase
// owns (and destroys) the provider once handed over.
struct Calls {
  int m_extension_queries = 0;
  int m_surface_creations = 0;
};

class FakeSurfaceProvider : public vulkan_graphix::SurfaceProvider {
public:
  FakeSurfaceProvider(
      Calls* calls, std::vector<const char*> extensions, VkExtent2D drawable) :
      m_calls(calls),
      m_extensions(std::move(extensions)),
      m_drawable(drawable) {}

  std::vector<const char*> requiredInstanceExtensions() const override {
    ++m_calls->m_extension_queries;
    return m_extensions;
  }
  bool createSurface(VkInstance, VkSurfaceKHR*) override {
    ++m_calls->m_surface_creations;
    return false;
  }
  VkExtent2D drawableExtent() const override { return m_drawable; }

private:
  Calls* m_calls;
  std::vector<const char*> m_extensions;
  VkExtent2D m_drawable;
};

class TestableTutorialBase : public vulkan_graphix::TutorialBase {
public:
  using TutorialBase::getSwapChainExtent;
  using TutorialBase::setSurfaceProvider;

  bool draw() override { return true; }
  bool childOnWindowSizeChanged() override { return true; }
  void childClear() override {}
};

// A host that is not an X11 program: derives from VulkanCore alone and
// supplies only the two swapchain hooks.
class CoreOnlyHost : public vulkan_graphix::VulkanCore {
public:
  using VulkanCore::getSwapChainExtent;
  using VulkanCore::setSurfaceProvider;

  bool childOnWindowSizeChanged() override { return true; }
  void childClear() override {}
};

// "Surface size unknown" the way a Wayland surface reports it.
VkSurfaceCapabilitiesKHR capabilitiesWithNoFixedSize() {
  VkSurfaceCapabilitiesKHR capabilities{};
  capabilities.currentExtent = {UINT32_MAX, UINT32_MAX};
  capabilities.minImageExtent = {1, 1};
  capabilities.maxImageExtent = {4096, 4096};
  return capabilities;
}

}  // namespace

TEST(
    SurfaceProviderTest, SwapchainSizeComesFromTheProviderWhenSurfaceHasNone) {
  TestableTutorialBase tutorial;
  Calls calls;
  tutorial.setSurfaceProvider(std::make_unique<FakeSurfaceProvider>(
      &calls, std::vector<const char*>{}, VkExtent2D{1280, 720}));
  VkSurfaceCapabilitiesKHR capabilities = capabilitiesWithNoFixedSize();

  const VkExtent2D extent = tutorial.getSwapChainExtent(capabilities);

  EXPECT_EQ(extent.width, 1280u);
  EXPECT_EQ(extent.height, 720u);
}

TEST(SurfaceProviderTest, ProviderSizeIsClampedToTheSurfaceLimits) {
  TestableTutorialBase tutorial;
  Calls calls;
  tutorial.setSurfaceProvider(std::make_unique<FakeSurfaceProvider>(
      &calls, std::vector<const char*>{}, VkExtent2D{8000, 600}));
  VkSurfaceCapabilitiesKHR capabilities = capabilitiesWithNoFixedSize();
  capabilities.maxImageExtent = {2048, 2048};

  const VkExtent2D extent = tutorial.getSwapChainExtent(capabilities);

  EXPECT_EQ(extent.width, 2048u);
  EXPECT_EQ(extent.height, 600u);
}

TEST(SurfaceProviderTest, UnknownProviderSizeFallsBackTo640By480) {
  TestableTutorialBase tutorial;
  Calls calls;
  tutorial.setSurfaceProvider(std::make_unique<FakeSurfaceProvider>(
      &calls, std::vector<const char*>{}, VkExtent2D{0, 0}));
  VkSurfaceCapabilitiesKHR capabilities = capabilitiesWithNoFixedSize();

  const VkExtent2D extent = tutorial.getSwapChainExtent(capabilities);

  EXPECT_EQ(extent.width, 640u);
  EXPECT_EQ(extent.height, 480u);
}

TEST(SurfaceProviderTest, SurfaceSizeWinsWhenTheSurfaceHasOne) {
  TestableTutorialBase tutorial;
  Calls calls;
  tutorial.setSurfaceProvider(std::make_unique<FakeSurfaceProvider>(
      &calls, std::vector<const char*>{}, VkExtent2D{1280, 720}));
  VkSurfaceCapabilitiesKHR capabilities{};
  capabilities.currentExtent = {800, 600};

  const VkExtent2D extent = tutorial.getSwapChainExtent(capabilities);

  EXPECT_EQ(extent.width, 800u);
  EXPECT_EQ(extent.height, 600u);
}

TEST(SurfaceProviderTest, CoreAloneIsNotReadyAndFallsBackTo640By480) {
  CoreOnlyHost host;
  VkSurfaceCapabilitiesKHR capabilities = capabilitiesWithNoFixedSize();

  const VkExtent2D extent = host.getSwapChainExtent(capabilities);

  EXPECT_FALSE(host.swapchainReady());
  EXPECT_EQ(extent.width, 640u);
  EXPECT_EQ(extent.height, 480u);
}

TEST(SurfaceProviderTest, CoreAloneUsesAnInstalledProviderForSize) {
  CoreOnlyHost host;
  Calls calls;
  host.setSurfaceProvider(std::make_unique<FakeSurfaceProvider>(
      &calls, std::vector<const char*>{}, VkExtent2D{1920, 1080}));
  VkSurfaceCapabilitiesKHR capabilities = capabilitiesWithNoFixedSize();

  const VkExtent2D extent = host.getSwapChainExtent(capabilities);

  EXPECT_EQ(extent.width, 1920u);
  EXPECT_EQ(extent.height, 1080u);
}

TEST(SurfaceProviderTest, XlibProviderNamesTheSurfaceAndXlibExtensions) {
  vulkan_graphix::os::WindowParameters parameters;
  vulkan_graphix::XlibSurfaceProvider provider(&parameters);

  const std::vector<const char*> extensions =
      provider.requiredInstanceExtensions();

  ASSERT_EQ(extensions.size(), 2u);
  EXPECT_STREQ(extensions[0], "VK_KHR_surface");
  EXPECT_STREQ(extensions[1], "VK_KHR_xlib_surface");
}

TEST(SurfaceProviderTest, XlibProviderWithNoWindowReportsUnknownSize) {
  vulkan_graphix::os::WindowParameters parameters;
  vulkan_graphix::XlibSurfaceProvider provider(&parameters);

  const VkExtent2D extent = provider.drawableExtent();

  EXPECT_EQ(extent.width, 0u);
  EXPECT_EQ(extent.height, 0u);
}

TEST(SurfaceProviderTest, XlibProviderReportsTheRealWindowSize) {
  vulkan_graphix::os::Window window;
  if (!window.create("surface provider test", 20, 20, 321, 123)) {
    GTEST_SKIP() << "no X display available";
  }
  vulkan_graphix::os::WindowParameters parameters = window.getParameters();
  vulkan_graphix::XlibSurfaceProvider provider(&parameters);

  const VkExtent2D extent = provider.drawableExtent();

  EXPECT_EQ(extent.width, 321u);
  EXPECT_EQ(extent.height, 123u);
}

// Run last in this binary and the only one that loads the Vulkan library.
TEST(SurfaceProviderTest, SurfaceProviderIsAskedForInstanceExtensions) {
  TestableTutorialBase tutorial;
  Calls calls;
  // An extension no driver has: instance creation must fail on it, which
  // shows the list came from the provider and not from a hard-coded Xlib
  // one - and must fail before any surface is requested.
  const bool prepared =
      tutorial.prepareVulkan(std::make_unique<FakeSurfaceProvider>(
          &calls,
          std::vector<const char*>{
              "VK_KHR_surface", "VK_KHR_not_a_real_window_system"},
          VkExtent2D{640, 480}));

  EXPECT_FALSE(prepared);
  EXPECT_GE(calls.m_extension_queries, 1);
  EXPECT_EQ(calls.m_surface_creations, 0);
}

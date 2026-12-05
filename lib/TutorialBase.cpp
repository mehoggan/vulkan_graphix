#include "vulkan_graphix/Tutorial/TutorialBase.h"

namespace vulkan_graphix {

TutorialBase::TutorialBase() :
    m_default_surface_provider(&m_window_parameters) {}

TutorialBase::~TutorialBase() = default;

bool TutorialBase::prepareVulkan(os::WindowParameters parameters) {
  m_window_parameters = parameters;
  return VulkanCore::prepareVulkan(nullptr);
}

bool TutorialBase::onWindowSizeChanged() {
  return VulkanCore::onWindowSizeChanged();
}

bool TutorialBase::readyToDraw() const { return swapchainReady(); }

SurfaceProvider& TutorialBase::defaultSurfaceProvider() {
  return m_default_surface_provider;
}

}  // namespace vulkan_graphix

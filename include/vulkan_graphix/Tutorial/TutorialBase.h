#ifndef VULKAN_GRAPHIX_TUTORIAL_TUTORIALBASE_H
#define VULKAN_GRAPHIX_TUTORIAL_TUTORIALBASE_H

#include "vulkan_graphix/OperatingSystem.h"
#include "vulkan_graphix/SurfaceProvider.h"
#include "vulkan_graphix/VulkanCore.h"
#include "vulkan_graphix/VulkanParameters.h"
#include "vulkan_graphix/XlibSurfaceProvider.h"

namespace vulkan_graphix {

// ************************************************************ //
// TutorialBase                                                 //
//                                                              //
// Base class for Vulkan more advanced tutorial classes: the    //
// window-neutral VulkanCore plus the X11 window plumbing       //
// (os::ProjectBase's input and draw hooks, an Xlib surface).   //
// ************************************************************ //
class TutorialBase : public VulkanCore, public os::ProjectBase {
public:
  TutorialBase();
  ~TutorialBase() override;

  using VulkanCore::prepareVulkan;
  // Brings Vulkan up presenting to an X11 window (what every tutorial does).
  bool prepareVulkan(os::WindowParameters parameters);

  bool onWindowSizeChanged() override;
  bool readyToDraw() const override;

protected:
  // The X11 provider over m_window_parameters, used unless prepareVulkan()
  // or setSurfaceProvider() installed another.
  SurfaceProvider& defaultSurfaceProvider() override;

  os::WindowParameters m_window_parameters;

private:
  XlibSurfaceProvider m_default_surface_provider;
};

}  // namespace vulkan_graphix

#endif  // VULKAN_GRAPHIX_TUTORIAL_TUTORIALBASE_H

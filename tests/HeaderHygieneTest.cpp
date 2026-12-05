// Guards the library's window-system-neutral headers: including them must
// not drag in X11. Xlib defines unprefixed macros (None, Bool, Status,
// Success, True, False, Always, ...) that collide with other code - Qt's
// headers in particular - so a host that is not an X11 program has to be
// able to include these headers freely, in any order relative to its own.
//
// The check is the preprocessor's: each guarded macro below is an #error if
// it is defined after the includes, so this file failing to compile is the
// test failing. The TEST body then proves the translation unit also uses
// those names as ordinary identifiers, exactly as a Qt translation unit
// does (Qt::None-style enumerators, a Status type).
//
// Tutorial/TutorialBase.h is deliberately not listed: it is an
// os::ProjectBase and so X11-bound by design.

#include "vulkan_graphix/Camera.h"
#include "vulkan_graphix/HeadlessSurfaceProvider.h"
#include "vulkan_graphix/Logging.h"
#include "vulkan_graphix/MapCamera.h"
#include "vulkan_graphix/Math/MathTypes.hpp"
#include "vulkan_graphix/OrbitCamera.h"
#include "vulkan_graphix/Render/Font.h"
#include "vulkan_graphix/Render/Mesh.h"
#include "vulkan_graphix/Render/Renderer.h"
#include "vulkan_graphix/Render/Texture.h"
#include "vulkan_graphix/Render/Vertex.h"
#include "vulkan_graphix/SurfaceProvider.h"
#include "vulkan_graphix/Tools.h"
#include "vulkan_graphix/VulkanCommon.h"
#include "vulkan_graphix/VulkanCommon/Descriptors.h"
#include "vulkan_graphix/VulkanCommon/FrameLoop.h"
#include "vulkan_graphix/VulkanCommon/Pipeline.h"
#include "vulkan_graphix/VulkanCommon/ResourceContext.h"
#include "vulkan_graphix/VulkanCore.h"
#include "vulkan_graphix/VulkanFunctions.h"
#include "vulkan_graphix/VulkanParameters.h"
#include "vulkan_graphix/WorldCamera.h"

#include <gtest/gtest.h>

#ifdef None
#error "a neutral vulkan_graphix header leaked X11's None macro"
#endif
#ifdef Bool
#error "a neutral vulkan_graphix header leaked X11's Bool macro"
#endif
#ifdef Status
#error "a neutral vulkan_graphix header leaked X11's Status macro"
#endif
#ifdef Success
#error "a neutral vulkan_graphix header leaked X11's Success macro"
#endif
#ifdef True
#error "a neutral vulkan_graphix header leaked X11's True macro"
#endif
#ifdef False
#error "a neutral vulkan_graphix header leaked X11's False macro"
#endif
#ifdef Always
#error "a neutral vulkan_graphix header leaked X11's Always macro"
#endif

namespace {

// Names an X11-including header would have turned into macros.
enum class Qualifier { None, Always, Success };
struct Status {
  bool m_ok = true;
};

TEST(HeaderHygieneTest, XlibNamesStayOrdinaryIdentifiers) {
  const Status status;
  EXPECT_TRUE(status.m_ok);
  EXPECT_NE(Qualifier::None, Qualifier::Always);
}

}  // namespace

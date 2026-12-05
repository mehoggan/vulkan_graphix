lib_LTLIBRARIES = libvulkan_graphix.la

libvulkan_graphix_la_CPPFLAGS = -Werror -Wall -pedantic \
		-I$(abs_top_srcdir)/include $(GLM_CFLAGS)

libvulkan_graphix_la_SOURCES = ./Ballistics.cpp \
														./BitmapFont.cpp \
														./Camera.cpp \
														./ChaseCamera.cpp \
															./EffectSimulation.cpp \
															./GameCatalog.cpp \
															./HellfireTank.cpp \
															./ImageAtlas.cpp \
															./LoggerHelpers.cpp \
															./Logging.cpp \
															./OperatingSystem.cpp \
															./OrbitCamera.cpp \
															./Render/Font.cpp \
															./Render/Mesh.cpp \
															./Render/Renderer.cpp \
															./Render/TexturedModel.cpp \
															./Render/Texture.cpp \
															./SkyboxGeometry.cpp \
															./TankOrientation.cpp \
															./TankPlacement.cpp \
															./TerrainGenerator.cpp \
															./Tools.cpp \
															./TutorialBase.cpp \
															./UiGeometry.cpp \
														./WorldCamera.cpp \
															./VulkanCommon.cpp \
														./VulkanCore.cpp \
												./HeadlessSurfaceProvider.cpp \
												./MapCamera.cpp \
															./VulkanCommon/Descriptors.cpp \
															./VulkanCommon/FrameLoop.cpp \
															./VulkanCommon/Pipeline.cpp \
															./VulkanCommon/ResourceContext.cpp \
															./VulkanFunctions.cpp \
														./VulkanParameters.cpp \
														./XlibSurfaceProvider.cpp

libvulkan_graphix_la_LIBADD = $(VULKAN_LIBS) $(X11_LIBS)

libvulkan_graphix_la_LDFLAGS = -pthread

if COVERAGE_ENABLED
libvulkan_graphix_la_CPPFLAGS += $(COVERAGE_CXXFLAGS)
libvulkan_graphix_la_LDFLAGS += $(COVERAGE_LDFLAGS)
endif

// MapCamera: placement, picking, camera-relative precision, and the
// interaction methods, all without a GPU or a window.

#include <cmath>

#include <gtest/gtest.h>

#include "vulkan_graphix/MapCamera.h"

namespace {

using vulkan_graphix::MapCamera;
using vulkan_graphix::Math::Vec3;

constexpr double kPi = 3.14159265358979323846;

MapCamera squareCamera() {
  MapCamera camera;
  camera.setViewport(1000.0, 1000.0);
  camera.setVerticalFieldOfView(kPi / 2.0);
  camera.setCenter({100.0, 200.0, 0.0});
  camera.setRange(1000.0);
  return camera;
}

}  // namespace

TEST(MapCameraTest, LooksStraightDownWithNorthUpByDefault) {
  const MapCamera camera = squareCamera();

  const Vec3<double> eye = camera.eye();
  EXPECT_NEAR(eye.x, 100.0, 1e-9);
  EXPECT_NEAR(eye.y, 200.0, 1e-9);
  EXPECT_NEAR(eye.z, 1000.0, 1e-9);
  EXPECT_NEAR(camera.up().y, 1.0, 1e-12);
  EXPECT_NEAR(camera.right().x, 1.0, 1e-12);
}

TEST(MapCameraTest, HeadingTurnsScreenUpTowardThatCompassDirection) {
  MapCamera camera = squareCamera();
  camera.setHeading(kPi / 2.0);  // facing east

  EXPECT_NEAR(camera.up().x, 1.0, 1e-12);
  EXPECT_NEAR(camera.up().y, 0.0, 1e-12);
}

TEST(MapCameraTest, TiltPullsTheEyeBackAlongTheOppositeHeading) {
  MapCamera camera = squareCamera();
  camera.setTilt(kPi / 3.0);  // facing north, so the eye sits south

  const Vec3<double> eye = camera.eye();
  EXPECT_NEAR(eye.x, 100.0, 1e-9);
  EXPECT_NEAR(eye.y, 200.0 - 1000.0 * std::sin(kPi / 3.0), 1e-9);
  EXPECT_NEAR(eye.z, 1000.0 * std::cos(kPi / 3.0), 1e-9);
}

TEST(MapCameraTest, HeadingWrapsAndTiltAndRangeClamp) {
  MapCamera camera = squareCamera();
  camera.setHeading(-kPi / 2.0);
  EXPECT_NEAR(camera.heading(), 1.5 * kPi, 1e-12);

  camera.setTilt(10.0);
  EXPECT_DOUBLE_EQ(camera.tilt(), MapCamera::maxTilt());
  camera.setTilt(-1.0);
  EXPECT_DOUBLE_EQ(camera.tilt(), 0.0);

  camera.setRangeLimits(10.0, 5000.0);
  camera.setRange(1.0);
  EXPECT_DOUBLE_EQ(camera.range(), 10.0);
  camera.setRange(1.0e9);
  EXPECT_DOUBLE_EQ(camera.range(), 5000.0);
}

TEST(MapCameraTest, TheFocusPointIsAtTheCenterOfTheViewport) {
  MapCamera camera = squareCamera();
  camera.setTilt(0.7);
  camera.setHeading(2.0);

  const auto pixel = camera.worldToScreen(camera.center());
  ASSERT_TRUE(pixel.has_value());
  EXPECT_NEAR(pixel->x, 500.0, 1e-6);
  EXPECT_NEAR(pixel->y, 500.0, 1e-6);

  const auto ground = camera.pickGround(500.0, 500.0);
  ASSERT_TRUE(ground.has_value());
  EXPECT_NEAR(ground->x, 100.0, 1e-6);
  EXPECT_NEAR(ground->y, 200.0, 1e-6);
}

TEST(MapCameraTest, PickingAndProjectingAreInverses) {
  MapCamera camera = squareCamera();
  camera.setTilt(0.9);
  camera.setHeading(0.4);

  const auto ground = camera.pickGround(300.0, 700.0);
  ASSERT_TRUE(ground.has_value());
  const auto pixel = camera.worldToScreen(*ground);
  ASSERT_TRUE(pixel.has_value());
  EXPECT_NEAR(pixel->x, 300.0, 1e-6);
  EXPECT_NEAR(pixel->y, 700.0, 1e-6);
}

TEST(MapCameraTest, PixelsAboveTheHorizonPickNothing) {
  MapCamera camera = squareCamera();
  camera.setTilt(MapCamera::maxTilt());  // 80 degrees, plus 45 of half view

  EXPECT_FALSE(camera.pickGround(500.0, 0.0).has_value());
  EXPECT_TRUE(camera.pickGround(500.0, 999.0).has_value());
}

TEST(MapCameraTest, ThingsBehindTheEyeDoNotProject) {
  const MapCamera camera = squareCamera();

  EXPECT_FALSE(camera.worldToScreen({100.0, 200.0, 5000.0}).has_value());
}

TEST(MapCameraTest, PanKeepsTheGrabbedGroundPointUnderTheCursor) {
  MapCamera camera = squareCamera();
  camera.setTilt(0.8);
  camera.setHeading(1.1);
  const auto grabbed = camera.pickGround(400.0, 600.0);
  ASSERT_TRUE(grabbed.has_value());

  camera.pan(400.0, 600.0, 450.0, 520.0);

  const auto now_under = camera.pickGround(450.0, 520.0);
  ASSERT_TRUE(now_under.has_value());
  EXPECT_NEAR(now_under->x, grabbed->x, 1e-6);
  EXPECT_NEAR(now_under->y, grabbed->y, 1e-6);
}

TEST(MapCameraTest, PanningNorthUpMovesTheCenterOppositeTheDrag) {
  MapCamera camera = squareCamera();

  camera.pan(500.0, 500.0, 500.0, 600.0);  // drag the map down the screen

  EXPECT_NEAR(camera.center().x, 100.0, 1e-6);
  EXPECT_NEAR(camera.center().y, 200.0 + 200.0, 1e-6);  // 1000 m / 500 px
}

TEST(MapCameraTest, ZoomAtKeepsThePointUnderTheCursorFixed) {
  MapCamera camera = squareCamera();
  camera.setTilt(0.6);
  const auto before = camera.pickGround(750.0, 300.0);
  ASSERT_TRUE(before.has_value());

  camera.zoomAt(750.0, 300.0, 2.0);

  EXPECT_NEAR(camera.range(), 500.0, 1e-9);
  const auto after = camera.pickGround(750.0, 300.0);
  ASSERT_TRUE(after.has_value());
  EXPECT_NEAR(after->x, before->x, 1e-6);
  EXPECT_NEAR(after->y, before->y, 1e-6);
}

TEST(MapCameraTest, MetersPerPixelFollowsRangeAndFieldOfView) {
  const MapCamera camera = squareCamera();  // 90 degrees, 1000 px, 1000 m

  EXPECT_NEAR(camera.metersPerPixel(), 2.0, 1e-9);
}

TEST(MapCameraTest, VisibleGroundQuadOfANadirViewIsASquare) {
  const MapCamera camera = squareCamera();

  const auto quad = camera.visibleGroundQuad();

  EXPECT_NEAR(quad[0].x, 100.0 - 1000.0, 1e-6);  // top left
  EXPECT_NEAR(quad[0].y, 200.0 + 1000.0, 1e-6);
  EXPECT_NEAR(quad[2].x, 100.0 + 1000.0, 1e-6);  // bottom right
  EXPECT_NEAR(quad[2].y, 200.0 - 1000.0, 1e-6);
}

TEST(MapCameraTest, VisibleGroundQuadStaysFiniteAboveTheHorizon) {
  MapCamera camera = squareCamera();
  camera.setTilt(MapCamera::maxTilt());

  const auto quad = camera.visibleGroundQuad();

  for (const auto& corner : quad) {
    EXPECT_TRUE(std::isfinite(corner.x));
    EXPECT_TRUE(std::isfinite(corner.y));
  }
  // Facing north: the top edge is farther north than the bottom edge.
  EXPECT_GT(quad[0].y, quad[3].y);
}

TEST(MapCameraTest, DepthRunsFromZeroAtTheNearPlaneToOneAtTheFarPlane) {
  const MapCamera camera = squareCamera();
  const auto matrix = camera.projection() * camera.view();

  for (const double distance : {camera.nearClip(), camera.farClip()}) {
    const Vec3<double> point = camera.eye() + camera.forward() * distance;
    const auto clip = matrix * vulkan_graphix::Math::Vec4<double>(point, 1.0);
    const double depth = clip.z / clip.w;
    EXPECT_NEAR(depth, distance == camera.nearClip() ? 0.0 : 1.0, 1e-9);
  }
}

TEST(MapCameraTest, CameraRelativeRenderingKeepsCentimetersAtWorldScale) {
  MapCamera camera = squareCamera();
  const double edge_of_world = 20037508.34;
  camera.setCenter({edge_of_world, -edge_of_world, 0.0});
  const Vec3<double> nearby = camera.center() + Vec3<double>(1.25, -2.5, 0.0);

  const Vec3<float> relative = camera.toRenderSpace(nearby);

  EXPECT_NEAR(relative.x, 1.25f, 1e-6f);
  EXPECT_NEAR(relative.y, -2.5f, 1e-6f);
  // What the same position would be as a plain float: metres off.
  const float naive = static_cast<float>(nearby.x);
  EXPECT_GT(std::fabs(naive - static_cast<float>(camera.center().x)), 0.0f);
  EXPECT_GT(
      std::fabs((naive - static_cast<float>(edge_of_world)) - 1.25f), 0.1f);
}

TEST(MapCameraTest, RelativeMatrixAgreesWithTheDoublePipeline) {
  MapCamera camera = squareCamera();
  camera.setCenter({19000000.0, 4000000.0, 0.0});
  camera.setTilt(0.5);
  camera.setHeading(0.3);
  const Vec3<double> world = camera.center() + Vec3<double>(120.0, 80.0, 5.0);

  const auto pixel = camera.worldToScreen(world);
  ASSERT_TRUE(pixel.has_value());
  const auto clip = camera.relativeViewProjection() *
      vulkan_graphix::Math::Vec4<float>(camera.toRenderSpace(world), 1.0f);
  const double screen_x = (clip.x / clip.w * 0.5 + 0.5) * 1000.0;
  const double screen_y = (clip.y / clip.w * 0.5 + 0.5) * 1000.0;

  EXPECT_NEAR(screen_x, pixel->x, 0.01);
  EXPECT_NEAR(screen_y, pixel->y, 0.01);
}

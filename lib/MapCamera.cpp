#include "vulkan_graphix/MapCamera.h"

#include <algorithm>
#include <cmath>

#include <glm/gtc/matrix_transform.hpp>

namespace vulkan_graphix {

namespace {

constexpr double kPi = 3.14159265358979323846;
constexpr double kTwoPi = 2.0 * kPi;
constexpr double kMaxTilt = 80.0 * kPi / 180.0;
// How far past the range the far clip may reach when looking at the
// horizon.
constexpr double kFarRangeCap = 50.0;

}  // namespace

MapCamera::MapCamera() :
    m_center(0.0, 0.0, 0.0),
    m_range(1000.0),
    m_min_range(1.0),
    m_max_range(5.0e7),
    m_heading(0.0),
    m_tilt(0.0),
    m_field_of_view(45.0 * kPi / 180.0),
    m_width(1.0),
    m_height(1.0) {}

void MapCamera::setViewport(double width, double height) {
  m_width = std::max(width, 1.0);
  m_height = std::max(height, 1.0);
}

void MapCamera::setCenter(const Math::Vec3<double>& center) {
  m_center = center;
}

void MapCamera::setRange(double range) {
  m_range = std::clamp(range, m_min_range, m_max_range);
}

void MapCamera::setRangeLimits(double minimum, double maximum) {
  m_min_range = std::max(minimum, 1.0e-3);
  m_max_range = std::max(maximum, m_min_range);
  m_range = std::clamp(m_range, m_min_range, m_max_range);
}

void MapCamera::setHeading(double heading) {
  m_heading = std::fmod(heading, kTwoPi);
  if (m_heading < 0.0) {
    m_heading += kTwoPi;
  }
}

void MapCamera::setTilt(double tilt) {
  m_tilt = std::clamp(tilt, 0.0, kMaxTilt);
}

void MapCamera::setVerticalFieldOfView(double radians) {
  m_field_of_view = std::clamp(radians, 0.01, kPi - 0.01);
}

const Math::Vec3<double>& MapCamera::center() const { return m_center; }
double MapCamera::range() const { return m_range; }
double MapCamera::heading() const { return m_heading; }
double MapCamera::tilt() const { return m_tilt; }
double MapCamera::verticalFieldOfView() const { return m_field_of_view; }
double MapCamera::viewportWidth() const { return m_width; }
double MapCamera::viewportHeight() const { return m_height; }
double MapCamera::maxTilt() { return kMaxTilt; }

double MapCamera::tanHalfFieldOfView() const {
  return std::tan(m_field_of_view * 0.5);
}

double MapCamera::aspectRatio() const { return m_width / m_height; }

Math::Vec3<double> MapCamera::forward() const {
  const double sin_tilt = std::sin(m_tilt);
  return {
      std::sin(m_heading) * sin_tilt,
      std::cos(m_heading) * sin_tilt,
      -std::cos(m_tilt)};
}

Math::Vec3<double> MapCamera::right() const {
  return {std::cos(m_heading), -std::sin(m_heading), 0.0};
}

Math::Vec3<double> MapCamera::up() const {
  return glm::cross(right(), forward());
}

Math::Vec3<double> MapCamera::eye() const {
  return m_center - forward() * m_range;
}

Math::Mat4<double> MapCamera::view() const {
  return glm::lookAt(eye(), m_center, up());
}

double MapCamera::nearClip() const {
  return std::max(0.1, 0.05 * m_range * std::cos(m_tilt));
}

double MapCamera::farClip() const {
  const double cap = kFarRangeCap * m_range;
  const Math::Vec3<double> origin = eye();
  double farthest = 0.0;
  for (const double x_pixel : {0.0, m_width}) {
    const std::optional<Math::Vec3<double>> hit =
        pickGround(x_pixel, 0.0, m_center.z);
    if (!hit.has_value()) {
      return cap;
    }
    farthest = std::max(farthest, glm::length(*hit - origin));
  }
  return std::clamp(farthest * 1.05, nearClip() * 10.0, cap);
}

Math::Mat4<double> MapCamera::projection() const {
  using Math::Vec4;
  const double near_clip = nearClip();
  const double far_clip = farClip();
  const double scale = 1.0 / tanHalfFieldOfView();
  // Vulkan clip space: depth 0..1 and +Y down, as Tools'
  // getPerspectiveProjectionMatrix() builds it, in double.
  return Math::Mat4<double>(
      Vec4<double>(scale / aspectRatio(), 0.0, 0.0, 0.0),
      Vec4<double>(0.0, -scale, 0.0, 0.0),
      Vec4<double>(0.0, 0.0, far_clip / (near_clip - far_clip), -1.0),
      Vec4<double>(
          0.0, 0.0, (near_clip * far_clip) / (near_clip - far_clip), 0.0));
}

Math::Vec3<double> MapCamera::renderOrigin() const { return m_center; }

Math::Mat4<float> MapCamera::relativeView() const {
  // The eye relative to the focus is at most `range` long, so the cast to
  // float loses nothing that matters however far the focus is from the
  // world origin.
  const Math::Mat4<double> relative =
      glm::lookAt(eye() - m_center, Math::Vec3<double>(0.0, 0.0, 0.0), up());
  return Math::Mat4<float>(relative);
}

Math::Mat4<float> MapCamera::relativeProjection() const {
  return Math::Mat4<float>(projection());
}

Math::Mat4<float> MapCamera::relativeViewProjection() const {
  // Multiplied in double, cast once.
  const Math::Mat4<double> relative =
      glm::lookAt(eye() - m_center, Math::Vec3<double>(0.0, 0.0, 0.0), up());
  return Math::Mat4<float>(projection() * relative);
}

Math::Vec3<float> MapCamera::toRenderSpace(
    const Math::Vec3<double>& world) const {
  return Math::Vec3<float>(world - m_center);
}

MapCamera::Ray MapCamera::screenToRay(double x_pixel, double y_pixel) const {
  // Pixels run down, camera-space up runs the other way.
  const double ndc_x = 2.0 * x_pixel / m_width - 1.0;
  const double ndc_y = 2.0 * y_pixel / m_height - 1.0;
  const double half = tanHalfFieldOfView();
  const Math::Vec3<double> direction =
      right() * (ndc_x * half * aspectRatio()) + up() * (-ndc_y * half) +
      forward();
  return {eye(), glm::normalize(direction)};
}

std::optional<Math::Vec3<double>> MapCamera::pickGround(
    double x_pixel, double y_pixel, double altitude) const {
  const Ray ray = screenToRay(x_pixel, y_pixel);
  if (ray.m_direction.z >= -1.0e-9) {
    return std::nullopt;
  }
  const double along = (altitude - ray.m_origin.z) / ray.m_direction.z;
  if (along <= 0.0) {
    return std::nullopt;
  }
  return ray.m_origin + ray.m_direction * along;
}

std::optional<Math::Vec3<double>> MapCamera::pickGround(
    double x_pixel, double y_pixel) const {
  return pickGround(x_pixel, y_pixel, m_center.z);
}

std::optional<Math::Vec2<double>> MapCamera::worldToScreen(
    const Math::Vec3<double>& world) const {
  const Math::Vec4<double> clip =
      projection() * view() * Math::Vec4<double>(world, 1.0);
  if (clip.w <= 0.0) {
    return std::nullopt;
  }
  return Math::Vec2<double>(
      (clip.x / clip.w * 0.5 + 0.5) * m_width,
      (clip.y / clip.w * 0.5 + 0.5) * m_height);
}

double MapCamera::metersPerPixel() const {
  return 2.0 * m_range * tanHalfFieldOfView() / m_height;
}

std::array<Math::Vec2<double>, 4> MapCamera::visibleGroundQuad() const {
  const std::array<Math::Vec2<double>, 4> corners = {
      Math::Vec2<double>(0.0, 0.0),
      Math::Vec2<double>(m_width, 0.0),
      Math::Vec2<double>(m_width, m_height),
      Math::Vec2<double>(0.0, m_height)};
  const double reach = farClip();
  std::array<Math::Vec2<double>, 4> quad{};
  for (std::size_t index = 0; index < corners.size(); ++index) {
    const Ray ray = screenToRay(corners[index].x, corners[index].y);
    const std::optional<Math::Vec3<double>> hit =
        pickGround(corners[index].x, corners[index].y, m_center.z);
    // A hit beyond the far clip is as good as a miss: nothing is drawn
    // there.
    if (hit.has_value() && glm::length(*hit - ray.m_origin) <= reach) {
      quad[index] = Math::Vec2<double>(hit->x, hit->y);
      continue;
    }
    const Math::Vec2<double> flat(ray.m_direction.x, ray.m_direction.y);
    const double length = glm::length(flat);
    const Math::Vec2<double> heading_flat = length > 1.0e-12
        ? flat / length
        : Math::Vec2<double>(std::sin(m_heading), std::cos(m_heading));
    quad[index] = Math::Vec2<double>(ray.m_origin.x, ray.m_origin.y) +
        heading_flat * reach;
  }
  return quad;
}

void MapCamera::pan(double from_x, double from_y, double to_x, double to_y) {
  const std::optional<Math::Vec3<double>> grabbed = pickGround(from_x, from_y);
  const std::optional<Math::Vec3<double>> under = pickGround(to_x, to_y);
  if (!grabbed.has_value() || !under.has_value()) {
    return;
  }
  m_center.x += grabbed->x - under->x;
  m_center.y += grabbed->y - under->y;
}

void MapCamera::zoomAt(double x_pixel, double y_pixel, double factor) {
  if (factor <= 0.0) {
    return;
  }
  const std::optional<Math::Vec3<double>> before =
      pickGround(x_pixel, y_pixel);
  setRange(m_range / factor);
  const std::optional<Math::Vec3<double>> after = pickGround(x_pixel, y_pixel);
  if (before.has_value() && after.has_value()) {
    m_center.x += before->x - after->x;
    m_center.y += before->y - after->y;
  }
}

void MapCamera::orbit(double delta_heading, double delta_tilt) {
  setHeading(m_heading + delta_heading);
  setTilt(m_tilt + delta_tilt);
}

}  // namespace vulkan_graphix

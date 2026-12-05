#ifndef VULKAN_GRAPHIX_MAPCAMERA_H
#define VULKAN_GRAPHIX_MAPCAMERA_H

#include <array>
#include <optional>

#include "vulkan_graphix/Math/MathTypes.hpp"

namespace vulkan_graphix {

// ************************************************************ //
// MapCamera                                                    //
//                                                              //
// An orbit camera for a map: it looks at a focus point on the  //
// ground from a range, a heading, and a tilt. Everything is in //
// double precision and knows nothing about a window system, a  //
// GUI toolkit, or a map projection: the world is a metric      //
// frame, +X east, +Y north, +Z up (for web maps, spherical     //
// Mercator meters), and screen positions are pixels with the   //
// origin at the top left, as every toolkit reports them.       //
//                                                              //
// A float matrix cannot hold a position in that frame (a float //
// resolves about 2 m at Mercator world scale), so rendering is //
// camera-relative: subtract renderOrigin() from every world    //
// position in double, then cast. toRenderSpace() does that,    //
// and relativeViewProjection() is the matching float matrix.   //
// Clip space follows the rest of the library (Vulkan: depth    //
// 0..1, +Y down).                                              //
// ************************************************************ //
class MapCamera {
public:
  struct Ray {
    Math::Vec3<double> m_origin;
    Math::Vec3<double> m_direction;  // unit length
  };

  MapCamera();

  // --- State ---------------------------------------------------- //
  // The pixel size of the drawable; the aspect ratio comes from it.
  void setViewport(double width, double height);
  // The focus point: what the camera orbits and what range is
  // measured to. Its Z is the altitude of the ground plane the
  // interaction methods below pick against.
  void setCenter(const Math::Vec3<double>& center);
  // Distance from the eye to the focus, meters; clamped to the range
  // limits.
  void setRange(double range);
  void setRangeLimits(double minimum, double maximum);
  // Radians clockwise from north, wrapped to [0, 2 pi).
  void setHeading(double heading);
  // Radians away from looking straight down, clamped to [0, maxTilt()].
  void setTilt(double tilt);
  void setVerticalFieldOfView(double radians);

  const Math::Vec3<double>& center() const;
  double range() const;
  double heading() const;
  double tilt() const;
  double verticalFieldOfView() const;
  double viewportWidth() const;
  double viewportHeight() const;
  // Looking nearly along the ground makes the visible area unbounded.
  static double maxTilt();

  // --- Placement ------------------------------------------------ //
  Math::Vec3<double> eye() const;
  Math::Vec3<double> forward() const;
  Math::Vec3<double> right() const;
  Math::Vec3<double> up() const;

  // --- Matrices ------------------------------------------------- //
  // World space, double: for tests and for CPU-side math.
  Math::Mat4<double> view() const;
  Math::Mat4<double> projection() const;
  double nearClip() const;
  double farClip() const;

  // Camera-relative, float: what a shader takes. Pair with
  // toRenderSpace() (or a model matrix translated by position - origin).
  Math::Vec3<double> renderOrigin() const;
  Math::Mat4<float> relativeView() const;
  Math::Mat4<float> relativeProjection() const;
  Math::Mat4<float> relativeViewProjection() const;
  Math::Vec3<float> toRenderSpace(const Math::Vec3<double>& world) const;

  // --- Screen <-> world ----------------------------------------- //
  // The ray through a pixel.
  Ray screenToRay(double x_pixel, double y_pixel) const;
  // Where that ray meets the horizontal plane at the given altitude;
  // nothing when it points at or above the horizon.
  std::optional<Math::Vec3<double>> pickGround(
      double x_pixel, double y_pixel, double altitude) const;
  // The same, on the focus point's own plane.
  std::optional<Math::Vec3<double>> pickGround(
      double x_pixel, double y_pixel) const;
  // Pixel position of a world point; nothing when it is behind the eye.
  std::optional<Math::Vec2<double>> worldToScreen(
      const Math::Vec3<double>& world) const;

  // Ground meters per pixel at the focus point: what a tile selector
  // compares against a tile level's resolution.
  double metersPerPixel() const;
  // The ground under the viewport corners (top left, top right, bottom
  // right, bottom left), in X/Y. A corner above the horizon is pushed out
  // to the far clip distance along its heading, so the quad stays finite.
  std::array<Math::Vec2<double>, 4> visibleGroundQuad() const;

  // --- Interaction ---------------------------------------------- //
  // Drags the map so the ground point under `from` ends up under `to`.
  // Call it once per pointer-move with the previous and the new pixel.
  void pan(double from_x, double from_y, double to_x, double to_y);
  // Scales the range by 1 / factor (> 1 zooms in) while keeping the
  // ground point under the pixel where it is.
  void zoomAt(double x_pixel, double y_pixel, double factor);
  // Turns the heading and tilt about the focus point.
  void orbit(double delta_heading, double delta_tilt);

private:
  double tanHalfFieldOfView() const;
  double aspectRatio() const;

  Math::Vec3<double> m_center;
  double m_range;
  double m_min_range;
  double m_max_range;
  double m_heading;
  double m_tilt;
  double m_field_of_view;
  double m_width;
  double m_height;
};

}  // namespace vulkan_graphix

#endif  // VULKAN_GRAPHIX_MAPCAMERA_H

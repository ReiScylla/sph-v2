#pragma once

#include <bgfx/bgfx.h>
#include <numbers>
#include <sph/data.h>

namespace Rendering::Shapes {
namespace internal {
struct VertexData {
  float x{};
  float y{};
  // Color is supplied with the format 0x[alpha, blue, green, red].
  uint32_t color{};
};

constexpr std::vector<VertexData>
CreateCircleVertices(unsigned int resolution) {
  std::vector<VertexData> vertices{};
  vertices.reserve(resolution);

  for (auto angle = 0.0f; angle < 2.0f * std::numbers::pi;
       angle += 2 * std::numbers::pi / static_cast<float>(resolution)) {
    vertices.push_back({std::cos(angle), std::sin(angle), 0xff0000ff});
  }

  return vertices;
}
} // namespace internal

// When constructing this class favor the static Create(...) function.
struct Circle {
  static inline Circle Create(unsigned int resolution) {
    Circle circle{};

    circle.vertexLayout.begin()
        .add(bgfx::Attrib::Position, 2, bgfx::AttribType::Float)
        .add(bgfx::Attrib::Color0, 4, bgfx::AttribType::Uint8, true)
        .end();

    const auto vertices = internal::CreateCircleVertices(resolution);
    circle.vertexBuffer = bgfx::createVertexBuffer(
        bgfx::makeRef(vertices.data(), std::size(vertices)),
        circle.vertexLayout);
    return circle;
  }

  inline ~Circle() {
    bgfx::destroy(vertexBuffer);
    bgfx::destroy(program);
  }

  bgfx::VertexLayout vertexLayout{};
  bgfx::VertexBufferHandle vertexBuffer{};
  bgfx::ProgramHandle program{};
};

// inline void drawCircle(SPH::Values::Position position, double radius,
//                        uint resolution) {
//   bgfx::VertexLayout vertices{};
//   vertices.begin()
//       .begin()
//       .add(bgfx::Attrib::Position, 3, bgfx::AttribType::Float)
//       .add(bgfx::Attrib::Color0, 4, bgfx::AttribType::Uint8, true)
//       .end();
// }

} // namespace Rendering::Shapes

#pragma once
#define GLFW_EXPOSE_NATIVE_X11
#include <GLFW/glfw3.h>
#include <bgfx/bgfx.h>
#include <expected>
#include <thread>

namespace Rendering {

namespace internal {

// Very naive approach at guaranteeing unique
static bgfx::ViewId viewIDCounter = 0;
static inline bgfx::ViewId GetViewID() { return viewIDCounter++; }
} // namespace internal
// class Renderer {
// public:
//   inline Renderer()
//       : window(sf::RenderWindow(sf::VideoMode(800, 600), "My window")) {}

// private:
//   sf::RenderWindow window;
// };

class SDLInitializationException : public std::exception {
public:
  inline SDLInitializationException(const char* message) : message(message) {}
  const char* what() { return message; }

private:
  const char* message{};
};

struct WindowProperties {
  std::string windowName{};
  unsigned int width{800};
  unsigned int height{600};
};

class Renderer {
public:
  // Constructor is deleted and Renderer::Create(...) should be favored,
  Renderer(WindowProperties&& properties);
  ~Renderer();

  // Due to being treated as a RAII graphics context,
  //     copying and moving is deleted.
  Renderer(const Renderer&) = delete;
  Renderer& operator=(const Renderer&) = delete;

  // Renderer& operator=(Renderer&&) = default;

  // std::jthread getContext() noexcept;

private:
  GLFWwindow* window;
  // std::jthread context;
  bgfx::ViewId viewID{};
};

} // namespace Rendering

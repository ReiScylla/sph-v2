#include <bgfx/bgfx.h>
#include <bgfx/platform.h>
#include <print>
#include <rendering/renderer.h>

#include <rendering/shapes/circle.h>

#define GLFW_EXPOSE_NATIVE_X11
#include <GLFW/glfw3native.h>
// Renderer::Renderer() {}

// std::expected<Renderer::Renderer, Renderer::InitializationError>
Rendering::Renderer::Renderer(Rendering::WindowProperties&& properties) {

  glfwInit();
  this->window = glfwCreateWindow(properties.width, properties.height,
                                  properties.windowName.data(), NULL, NULL);

  bgfx::PlatformData pd;
  // and give the pointer to the window to pd
  // pd.ndt = wmi.info.x11.display;
  pd.ndt = glfwGetX11Display();
  pd.nwh = (void*)(uintptr_t)glfwGetX11Window(this->window);

  bgfx::Init bgfx_init;
  bgfx_init.type = bgfx::RendererType::Count; // auto choose renderer
  bgfx_init.resolution.width = properties.width;
  bgfx_init.resolution.height = properties.height;
  bgfx_init.resolution.reset = BGFX_RESET_VSYNC;
  bgfx_init.platformData = pd;
  bgfx::init(bgfx_init);

  // bgfx::setDebug(BGFX_DEBUG_TEXT | BGFX_DEBUG_STATS);

  this->viewID = internal::GetViewID();

  bgfx::setViewClear(this->viewID, BGFX_CLEAR_COLOR, 0x443355FF, 1.0f, 0);
  bgfx::setViewRect(this->viewID, 0, 0, bgfx::BackbufferRatio::Equal);
  // this->context.swap(renderingLoop);

  constexpr auto circleResolution = 64;
  auto circle = Rendering::Shapes::Circle::Create(circleResolution);

  while (!glfwWindowShouldClose(this->window)) {
    bgfx::touch(this->viewID);

    bgfx::frame();
    glfwPollEvents();
  }
}

Rendering::Renderer::~Renderer() {
  bgfx::shutdown();

  glfwDestroyWindow(this->window);
  glfwTerminate();

  // // Free up window
  // SDL_DestroyWindow(this->window);
  // // Shutdown SDL
  // SDL_Quit();
}

// std::jthread Rendering::Renderer::getContext() noexcept {
//   return std::move(this->context);
// }

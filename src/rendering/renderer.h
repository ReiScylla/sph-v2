#pragma once
#include <SFML/Graphics.hpp>
#include <functional>

namespace Rendering {

struct WindowProperties {
  std::string name{};
  unsigned int width{800};
  unsigned int height{600};
};

struct Renderer {
  Renderer() = delete;
  inline Renderer(Rendering::WindowProperties&& properties) {
    this->window.create(sf::VideoMode(properties.width, properties.height),
                        properties.name, sf::Style::Default);
  };

  sf::RenderWindow window{};
  std::function<void(sf::RenderWindow&)> drawCall{};
};

void Run(Renderer& renderer);

} // namespace Rendering

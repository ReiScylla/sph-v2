#include <SFML/Graphics.hpp>
#include <rendering/renderer.h>

void Rendering::Run(Rendering::Renderer& renderer) {
  while (renderer.window.isOpen()) {
    renderer.window.clear();

    sf::Event event;
    while (renderer.window.pollEvent(event)) {
      if (event.type == sf::Event::Closed)
        renderer.window.close();
    }

    renderer.drawCall(renderer.window);
    renderer.window.display();
  }
}

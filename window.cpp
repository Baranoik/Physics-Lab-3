#include "physics.h"
#include <SFML/Graphics.hpp>
#include <string>

// Все координаты увеличиваем вдвое, чтобы лучше видеть маленькие блоки.
void draw_body(sf::RenderWindow& window, Body body, sf::Color color){
  float size = body.size * 2;
  sf::RectangleShape square;
  square.setSize({size, size});
  square.setPosition({float(body.x * 2), float(body.y * 2)});
  square.setFillColor(color);
  window.draw(square);
}

// В SFML 2 и 3 события читаются по-разному.
void read_keys(sf::RenderWindow& window, Scene& scene, int& mode, int& frame, bool& pause){
  using Key = sf::Keyboard::Key;
#if SFML_VERSION_MAJOR >= 3
  while(auto event = window.pollEvent()){
    if(event->is<sf::Event::Closed>()){
      window.close();
      return;
    }
    auto button = event->getIf<sf::Event::KeyPressed>();
    if(!button) continue;
    Key key = button->code;
#else
  sf::Event event;
  while(window.pollEvent(event)){
    if(event.type == sf::Event::Closed){
      window.close();
      return;
    }
    if(event.type != sf::Event::KeyPressed) continue;
    Key key = event.key.code;
#endif
    if(key == Key::Escape){
      window.close();
      return;
    }
    if(key == Key::Space) pause = !pause;
    if(key == Key::R || (key >= Key::Num1 && key <= Key::Num4)){
      if(key != Key::R) mode = int(key) - int(Key::Num0);
      scene = Scene();
      frame = 0;
      pause = false;
    }
  }
}

int main(){
#if SFML_VERSION_MAJOR >= 3
  sf::VideoMode screen({FIELD_WIDTH * 2, 360});
#else
  sf::VideoMode screen(FIELD_WIDTH * 2, 360);
#endif
  sf::RenderWindow window(screen, "Physics");
  window.setKeyRepeatEnabled(false);
  window.setFramerateLimit(60);

  Scene scene;
  int mode = CCD;
  int frame = 0;
  bool pause = false;
  sf::Clock timer;
  const std::string names[] = {"", "Discrete", "CCD", "Multi-rate", "All 240 Hz"};

  while(window.isOpen()){
    read_keys(window, scene, mode, frame, pause);
    if(!window.isOpen()) break;

    // Замедляем только показ. Один шаг сцены по-прежнему равен 1/60 секунды.
    if(pause) timer.restart();
    int delay = frame < 10 ? 150 : 16;
    if(timer.getElapsedTime().asMilliseconds() >= delay && !pause){
      timer.restart();
      scene.next_frame(mode);
      frame++;

    }

    window.setTitle(names[mode] + " | frame " + std::to_string(frame)
                    + " | hits " + std::to_string(scene.hits) + " | 1-4 mode, R restart, Space pause, Esc exit");
    window.clear(sf::Color(13, 25, 43));
    for(auto wall : scene.walls) draw_body(window, wall, sf::Color::White);
    for(auto body : scene.slow) draw_body(window, body, sf::Color(70, 220, 210));
    for(auto block : scene.stack) draw_body(window, block, sf::Color(145, 195, 255));
    for(auto body : scene.fast) draw_body(window, body, sf::Color(255, 165, 0));
    window.display();
  }
}

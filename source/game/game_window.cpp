#include "game_window.h"

GameWindow::GameWindow(): _dpi(1.0), _fps(60) { }

void GameWindow::initialize(const std::string& title, uint32 width, uint32 height,
                            float dpi, uint32 fps) {
    // Set game window settings
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 4;

    // Create window
    sf::Vector2u size(width, height);
    _window.create(sf::VideoMode(size), "Guidestar: The New Odyssey",
                   sf::Style::None, sf::State::Windowed, settings);

    // Set DPI and FPS
    set_dpi(dpi);
    set_fps(fps);
}

void GameWindow::display() { _window.display(); }
void GameWindow::close() { _window.close(); }
sf::RenderWindow& GameWindow::base() { return _window; }
const sf::RenderWindow& GameWindow::base() const { return _window; }
uint32 GameWindow::width_actual() const { return _window.getSize().x; }
uint32 GameWindow::width_logical() const { return (float)width_actual() / _dpi; }
uint32 GameWindow::height_actual() const { return _window.getSize().y; }
uint32 GameWindow::height_logical() const { return (float)height_actual() / _dpi; }

void GameWindow::set_dimensions(uint32 width, uint32 height) {
    sf::Vector2u size(width, height);
    _window.setSize(size);
}

float GameWindow::dpi() const { return _dpi; }
void GameWindow::set_dpi(float dpi) { _dpi = dpi; }
int GameWindow::fps() const { return _fps; }
void GameWindow::set_fps(int fps) { _fps = fps; _window.setFramerateLimit(_fps); }

#include <SFML/Graphics.hpp>
#include <random>
#include <time.h>
#include <iostream>
#include <vector>
#include <unordered_map>

#include "Logger.h"

class GameContext {
public:
    sf::RenderWindow* getRenderWindow() {
        return &window;
    }

    const sf::Font& getFont(const char* name) {
        if (fonts.find(name) != fonts.end())
            return fonts[name];

        throw new std::out_of_range("Could not find requested font!");
    }

    const sf::Vector2f getMousePosition() {
        auto pos = sf::Mouse::getPosition(window);
        return sf::Vector2f(pos.x, pos.y);
    }

    bool addFont(const char* name, const char* path) {
        sf::Font font;
        if (!font.loadFromFile(path)) {
            ERROR_LOG("Failed to load font!");
            return false;
        }

        fonts.emplace(name, std::move(font));
    }

private:
    sf::RenderWindow window;
    std::unordered_map<const char*, sf::Font> fonts;
};

class GameItem {
public:
    void _setContext(GameContext* context) {
        m_context = context;
    }

    virtual void setPosition(float x, float y) {
        m_x = x;
        m_y = y;
    }

    virtual sf::Vector2f getPosition() {
        return sf::Vector2f(m_x, m_y);
    }

protected:
    GameContext* m_context;

    float m_x, m_y, m_width, m_height;
};

class Interactable : public GameItem {
public:
    Interactable() {}

    virtual void onHover() {}
    virtual void onClick() {}
};

int main()
{
    srand(time(NULL));

    GameContext gameContext;

    sf::RenderWindow* window = gameContext.getRenderWindow();
    window->create(sf::VideoMode::getDesktopMode(), "Demo", sf::Style::Close);

    gameContext.addFont("arial", "fonts/arial.ttf");

    sf::Text txt("Hello World!", gameContext.getFont("arial"));

    sf::Clock clock;
    float dt = 1.f / 60.f;

    while (window->isOpen()) {
        sf::Event e;
        while (window->pollEvent(e)) {
            if (e.type == sf::Event::Closed || (e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::Escape))
                window->close();
        }

        window->clear();

        window->draw(txt);

        window->display();

        //Set delta time
        dt = clock.restart().asSeconds();
    }
   
    return 0;
}
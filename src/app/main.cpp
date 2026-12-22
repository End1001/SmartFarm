#include <iostream>
#include <string>

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Image.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <nlohmann/json.hpp>
#include <picosha2/picosha2.h>

int main() {
    sf::Clock clock;
    const sf::VideoMode desktopMode = sf::VideoMode::getDesktopMode();

    sf::Image image;
    image.create(16U, 16U, sf::Color::Green);
    const sf::Vector2u imageSize = image.getSize();

    const nlohmann::json metadata = {
        {"project", "SmartFarm"},
        {"stage", 0},
        {"screenWidth", desktopMode.width},
        {"screenHeight", desktopMode.height},
        {"imageWidth", imageSize.x},
        {"imageHeight", imageSize.y}
    };

    const std::string payload = metadata.dump();
    const std::string digest = picosha2::hash256_hex_string(payload);
    const sf::Int64 elapsedMicroseconds = clock.getElapsedTime().asMicroseconds();

    std::cout << "SmartFarm smoke test OK\n"
              << "Payload: " << payload << '\n'
              << "SHA-256: " << digest << '\n'
              << "Desktop: " << desktopMode.width << 'x' << desktopMode.height << '\n'
              << "Image: " << imageSize.x << 'x' << imageSize.y << '\n'
              << "Elapsed (us): " << elapsedMicroseconds << '\n';

    return 0;
}

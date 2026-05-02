#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Window/Event.hpp>

#include "ui/component/Color.hpp"
#include "ui/component/Constants.hpp"
#include "ui/component/Widgets.hpp"

namespace ui {

TextInput::TextInput(sf::Vector2f position, sf::Vector2f size,
                     const sf::Font& font, const std::string& initial)
    : Widget(position, size), text_(initial), font_(font) {}

void TextInput::handleEvent(sf::Event& event, sf::RenderWindow&) {
  if (!isActive_ || !isVisible_) return;
  if (event.type == sf::Event::TextEntered) {
    const auto unicode = event.text.unicode;
    if (unicode == 8) {  // Backspace
      if (!text_.empty()) {
        text_.pop_back();
        if (onChanged_) onChanged_(text_);
      }
    } else if (unicode >= 32 && unicode < 127) {
      const char c = static_cast<char>(unicode);
      if (!filter_ || filter_(c)) {
        text_ += c;
        if (onChanged_) onChanged_(text_);
      }
    }
  }
}

void TextInput::render(sf::RenderWindow& window) {
  if (!isVisible_) return;

  sf::RectangleShape bg(size_);
  bg.setPosition(position_);
  bg.setFillColor(palette::white);
  bg.setOutlineColor(palette::black);
  bg.setOutlineThickness(size::lineThickness);
  window.draw(bg);

  sf::Text txt(text_ + "|", font_,
               static_cast<unsigned>(typography::dialogBody));
  txt.setFillColor(palette::black);
  txt.setPosition(
      position_.x + size::lineThickness * 2 + 4,
      position_.y + (size_.y - txt.getLocalBounds().height) / 2.0f - 2);
  window.draw(txt);
}

}  // namespace ui

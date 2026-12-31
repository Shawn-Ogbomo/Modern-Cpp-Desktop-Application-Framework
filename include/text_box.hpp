#ifndef TEXT_BOX_HPP
#define TEXT_BOX_HPP

#include <SFML/System/Clock.hpp>

#include <span>
#include <SFML/Graphics.hpp>

#include "../include/state.hpp"
#include "../include/util.hpp"

namespace Text_Box_Aliases_Constants
{
    constexpr auto character_limit = 3;
    constexpr auto caret_start_pos = sf::Vector2f{ 425.0f, 440.0f };
    constexpr auto cerulean_blue = sf::Color{ 21,73,120 };
    constexpr auto peach_beige = sf::Color{ 236,203,180 };
    constexpr auto slate_blue = sf::Color{ 33,46,82 };
    constexpr auto slate_blue_transparent = sf::Color{ 33,46,82,235 };
};

namespace TBAC = Text_Box_Aliases_Constants;

class Caret : public sf::Drawable
{
public:
    Caret()
    {
        internal_clock.stop();
        indicator.setCharacterSize(22);
        indicator.setPosition(TBAC::caret_start_pos);
        indicator.setFillColor(TBAC::cerulean_blue);
        indicator.rotate(sf::degrees(-11.3f));
    }

    auto idle() & -> void;
    auto timer() & ->sf::Clock& { return internal_clock; }
    auto symbol() & -> sf::Text& { return indicator; };
    auto key_entered() & ->Button_Names::Confirm& { return key_pressed; }
    auto no_input() const& ->bool { return !static_cast<bool>(key_pressed); }
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
private:
    sf::Clock internal_clock;
    ButtonMode state{};
    sf::Text indicator{ Util::load_font(), '|' };
    Button_Names::Confirm key_pressed{};
};

class Text_Field : public sf::Drawable
{
public:
    Text_Field() = default;

    explicit Text_Field(sf::RectangleShape) : field{ { 170,30 } }
    {
        field.setPosition({ TBAC::caret_start_pos });
        field.setFillColor(TBAC::peach_beige);
        text.setPosition({ TBAC::caret_start_pos });
        text.setCharacterSize(26);
        text.setFillColor(TBAC::cerulean_blue);
    }

    auto caret() & -> Caret& { return internal_caret; }
    auto clear() & -> void;
    auto value() const& -> const sf::Text& { return text; }

    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override
    {
        target.draw(field);
        target.draw(internal_caret);
        target.draw(text);
    }

    auto operator +=(sf::Keyboard::Scancode c) & -> void;
    auto operator -=(sf::Keyboard::Scancode) & -> void;
private:
    Caret internal_caret;
    sf::RectangleShape field;
    sf::Text text{ Util::load_font() };
    std::string buffer;
};

struct Prompts
{
    std::array <std::string, TBAC::character_limit> labels{
        "Are You\nSure?",
        "Log Win To\nDatabase?",
        "Enter Alias:"
    };
};

inline auto get_prompts() -> const Prompts&
{
    static const auto messages = Prompts{};
    return messages;
}

class Text_Box : public sf::Drawable
{
public:
    Text_Box() = default;

    Text_Box(std::string_view text, sf::Sprite& tb
        , const sf::RenderWindow& rws);

    operator bool()const& { return static_cast<bool>(internal_state); }

    auto prompt() const& ->const sf::Text&;
    auto prompt() & ->sf::Text&;

    auto img() const& -> const sf::Sprite& { return internal_img.front(); }
    auto img() & -> sf::Sprite& { return internal_img.front(); }

    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
private:
    ButtonMode internal_state{};
    std::span<sf::Sprite> internal_img;
    sf::Text internal_prompt{ Util::load_font() };
};

class Input_Box : public sf::Drawable
{
public:
    Input_Box() = default;

    Input_Box(std::string_view text, sf::Sprite& tb
        , const sf::RenderWindow& rws
        , sf::RectangleShape rs);

    operator bool()const& { return static_cast<bool>(internal_state); }

    auto prompt() const& ->const sf::Text&;
    auto prompt() & ->sf::Text&;

    auto img() const& -> const sf::Sprite& { return internal_img.front(); }
    auto img() & -> sf::Sprite& { return internal_img.front(); }

    auto field() & ->Text_Field& { return internal_field; }

    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
private:
    ButtonMode internal_state{};
    Text_Field internal_field;
    std::span<sf::Sprite> internal_img;
    sf::Text internal_prompt{ Util::load_font() };
};

template <typename T>
concept Is_Text_Box = std::same_as<T, Text_Box>
|| std::same_as<T, Input_Box>;

#endif // TEXT_BOX_HPP
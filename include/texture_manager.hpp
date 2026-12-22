#ifndef TEXTURE_MANAGER_HPP
#define TEXTURE_MANAGER_HPP

#include <SFML/Graphics.hpp>

#include <filesystem>
#include <ranges>

namespace Texture_Constants
{
    constexpr auto card_limit = 53;
    constexpr auto button_limit = 5;
    constexpr auto text_box_limit = 2;
};

namespace TC = Texture_Constants;

inline auto default_texture() -> const sf::Texture&
{
    static const auto  t = sf::Texture{};
    return t;
}

class Card_Manager
{
    using Pair_Path_Texture = std::pair<std::filesystem::path, sf::Texture>;
    using Card_Textures = std::array<Pair_Path_Texture, TC::card_limit>;
public:
    Card_Manager() { load_textures(); }
    auto textures()const& -> const Card_Textures& { return internal_textures; }
private:
    auto load_textures() & -> void;
    Card_Textures internal_textures;
};

struct Texture_Forms
{
    sf::Texture state1{ default_texture() };
    sf::Texture state2{ default_texture() };
    sf::Texture state3{ default_texture() };
};

class Button_Manager
{
    using Media_Textures = std::array<Texture_Forms, TC::button_limit>;
public:
    Button_Manager() { load_textures(); }

    auto textures()const&
        -> const Media_Textures&
    {
        return internal_textures;
    }
private:
    auto load_textures() & -> void;
    Media_Textures internal_textures;
};

class General_Buttons
{
public:
    General_Buttons() { load_textures(); }

    auto textures() const& -> const Texture_Forms&
    {
        return internal_textures;
    }
private:
    auto load_textures() & -> void;
    Texture_Forms internal_textures;
};

struct Text_Boxes
{
    using Textures = std::array<sf::Texture, TC::text_box_limit>;
    Text_Boxes() { load_textures(); };
    auto load_textures() & -> void;
    Textures t;
};

class Texture_Manager
{
public:
    Texture_Manager() :text_box{ sf::Sprite{ internal_text_boxes.t.front() }
        , sf::Sprite{ internal_text_boxes.t.back() } }
    {}

    auto cards() const& -> const Card_Manager& { return card_manager; }
    auto media_buttons() const& -> const Button_Manager& { return button_manager; }
    auto general_buttons() const& ->const General_Buttons& { return internal_general_buttons; }
    auto text_boxes() & -> std::array<sf::Sprite,TC::text_box_limit>& { return text_box; }
private:
    Card_Manager card_manager;
    Button_Manager button_manager;
    General_Buttons internal_general_buttons;
    Text_Boxes internal_text_boxes;
    std::array<sf::Sprite, TC::text_box_limit> text_box;
};

#endif // TEXTURE_MANAGER_HPP
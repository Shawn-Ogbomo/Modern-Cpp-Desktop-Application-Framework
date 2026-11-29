#ifndef MENU_HPP
#define MENU_HPP

#include <SFML/Graphics.hpp>
#include <SFML/System/Clock.hpp>

#include <format>
#include <ranges>
#include <string>
#include <vector>

#include "../include/button.hpp"
#include "../include/component_manager.hpp"
#include "../include/directory_manager.hpp"
#include "../include/random_number_gen.hpp"
#include "../include/sqlite3.h"
#include "../include/state.hpp"
#include "../include/text_box.hpp"
#include "../include/texture_manager.hpp"
#include "../include/util.hpp"

namespace Button_Aliases
{
    constexpr auto limit = 2;

    using CMB = Button <Button_Names::Confirm>;
    using IMB = Button <Button_Names::Confirm_Input>;
    using GSB = Button <Button_Names::Game_State>;
    using EMB = Button < Button_Names::Exit>;
    using DBB = Button <Button_Names::General>;

    using Game_State_Buttons = std::array<GSB, limit>;
    using Confirmation_Buttons = std::array<CMB, limit>;
    using Exit_Buttons = std::array<EMB, limit>;
    using Input_Buttons = std::array<IMB, limit>;
    using Database_Buttons = std::array<DBB, limit + 1>;
};

namespace BA = Button_Aliases;

class Game_State_Menu : public sf::Drawable
{
    using M_P = Menu_Properties<BA::Game_State_Buttons, BA::GSB>;
public:
    explicit  Game_State_Menu(const General_Buttons& gb);

    auto operator = (Game_State_Menu&&)
        -> Game_State_Menu & = delete;

    auto operator()(const std::ranges::ref_view<std::deque<Card>> p
        , Component_Manager& cm, Menu_Manager& mm) -> void;

    auto operator++() & -> const Game_State_Menu&;
    operator bool() const { return static_cast<bool>(menu_properties.mode); }

    auto clicked_button() & -> std::span<BA::GSB>& { return menu_properties.spn; }

    auto update_game_state(Button_Names::Game_State g_state
        , Component_Manager& cm, Menu_Manager& mm) & ->void;

    auto state() & -> ButtonMode& { return menu_properties.mode; };
    auto status() const& -> const Button_Names::Game_State& { return internal_state; }
    auto buttons() & -> BA::Game_State_Buttons& { return menu_properties.state_buttons; }
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
private:
    struct Lose_Condition
    {
        auto operator()(const Card& card)const ->bool;
    };

    sf::Text move{ Util::load_font() };
    sf::Text game_id_t{ Util::load_font() };
    sf::Text game_state{ Util::load_font() };
    std::size_t game_id{};
    std::size_t move_count{};
    Button_Names::Game_State internal_state{};
    M_P menu_properties{ ButtonMode::on };
};

class Exit_Menu : public sf::Drawable
{
    using M_P = Menu_Properties<BA::Exit_Buttons, BA::EMB>;
public:
    explicit  Exit_Menu(const General_Buttons& gb);

    auto operator = (Exit_Menu&&)
        -> Exit_Menu & = delete;

    operator bool() const { return static_cast<bool>(menu_properties.mode); }

    auto clicked_button() & -> std::span<BA::EMB>& { return menu_properties.spn; }
    auto buttons() & -> BA::Exit_Buttons& { return menu_properties.state_buttons; }
    auto state() & -> ButtonMode& { return menu_properties.mode; }
    auto restart() const& ->  bool { return internal_status; }
    auto restart() & -> bool& { return internal_status; }
    auto state_manager(Component_Manager& cm, Menu_Manager& mm) & ->void;
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
private:
    bool internal_status{};
    M_P menu_properties{ ButtonMode::on };
};

class Confirmation_Menu : public sf::Drawable
{
    using M_P = Menu_Properties<BA::Confirmation_Buttons, BA::CMB>;
public:
    explicit Confirmation_Menu(const General_Buttons& gb, sf::Sprite& tb
        , const sf::RenderWindow& rws);

    auto operator = (Confirmation_Menu&&)
        -> Confirmation_Menu & = delete;

    operator bool() const { return static_cast<bool>(menu_properties.mode); }

    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    auto clicked_button() & -> std::span<BA::CMB>& { return menu_properties.spn; }
    auto buttons() & -> BA::Confirmation_Buttons& { return menu_properties.state_buttons; }
    auto state() & -> ButtonMode& { return menu_properties.mode; };

    auto state_manager(Component_Manager& c_m, Exit_Menu& em
        , Game_State_Menu& gsm, Menu_Manager& mm) & ->void;

    auto text_box() & -> Text_Box& { return internal_text_box; }
private:
    Text_Box internal_text_box;
    M_P menu_properties;
};

class Input_Menu : public sf::Drawable
{
    using M_P = Menu_Properties<BA::Input_Buttons, BA::IMB>;
public:
    explicit Input_Menu(const General_Buttons& gb, sf::Sprite& tb
        , const sf::RenderWindow& rw);

    auto operator = (Input_Menu&&)
        -> Input_Menu & = delete;

    operator bool() const { return static_cast<bool>(menu_properties.mode); }

    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    auto clicked_button() & -> std::span<BA::IMB>& { return menu_properties.spn; }
    auto buttons() & -> BA::Input_Buttons& { return menu_properties.state_buttons; }
    auto state() & -> ButtonMode& { return menu_properties.mode; };
    auto state_manager(Component_Manager& cm, Menu_Manager& mm) & ->void;
    auto text_box() & -> Input_Box& { return internal_text_box; }
private:
    Input_Box internal_text_box;
    M_P menu_properties;
};

struct Record
{
    int id{};
    int moves{};
    std::string alias;
    std::string elapsed_time;
    Button_Names::Game_State state{};
};

class Database_Manager : public sf::Drawable
{
    using M_P = Menu_Properties<BA::Database_Buttons, BA::DBB>;
public:
    Database_Manager();  ///Create the table here.. evaluate it against exists table SQLlite command

    auto operator = (Database_Manager&&)
        -> Database_Manager & = delete;

    operator bool() const { return static_cast<bool>(menu_properties.mode); };

    auto state() & -> ButtonMode& { return menu_properties.mode; };
    auto clicked_button() & -> std::span<BA::DBB>& { return menu_properties.spn; }
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
private:
    sf::Sprite text_box{ default_texture() };
    M_P menu_properties;
    std::unique_ptr<sqlite3*> conn;
    std::vector<Record> recs;
};

auto read(Database_Manager& dmb);
auto write(Database_Manager& dbm);

auto configure_buttons(std::string_view sv1, std::string_view sv2,
    auto& state_buttons, const General_Buttons& gb, auto& text_box, auto button) -> void
{
    const auto dimensions_textbox = sf::Vector2f{ text_box.img()
        .getGlobalBounds().size };

    for (auto index = decltype(button){};
        const auto& [key, val] : Button_Names::buttons(sv1, sv2))
    {
        const auto pos = static_cast<int>(index);

        state_buttons[pos] = { gb.textures(), index
            ,{ val , text_box.img().getGlobalBounds().position.y
            + dimensions_textbox.y - 50.0f }, key };

        state_buttons[pos].label.move({ (85.0f - state_buttons
           [pos].label.getGlobalBounds().size.x) / 2 , 0 });

        ++index;
    }
}

#endif //MENU_HPP
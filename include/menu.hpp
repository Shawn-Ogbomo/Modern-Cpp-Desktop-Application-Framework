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
#include "../include/time_status.hpp"

namespace Button_Aliases_Constants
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

namespace BAS = Button_Aliases_Constants;

class Game_State_Menu : public sf::Drawable
{
    using M_P = Menu_Properties<BAS::Game_State_Buttons, BAS::GSB>;
public:
    explicit  Game_State_Menu(const General_Buttons& gb);

    auto operator = (Game_State_Menu&&)
        -> Game_State_Menu & = delete;

    auto operator()(const std::ranges::ref_view<std::deque<Card>> p
        , Component_Manager& cm, Menu_Manager& mm) -> void;

    auto operator++() & -> const Game_State_Menu&;
    operator bool() const { return static_cast<bool>(menu_properties.mode); }

    auto clicked_button() & -> std::span<BAS::GSB>& { return menu_properties.spn; }

    auto update_game_state(Button_Names::Game_State g_state
        , Component_Manager& cm, Menu_Manager& mm) & ->void;

    auto state() & -> ButtonMode& { return menu_properties.mode; };
    auto status() const& -> const Button_Names::Game_State& { return internal_state; }
    auto buttons() & -> BAS::Game_State_Buttons& { return menu_properties.state_buttons; }
    auto id() const& -> int { return game_id; }
    auto moves() const& -> int { return move_count; }

    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
private:
    struct Lose_Condition
    {
        auto operator()(const Card& card)const ->bool;
    };

    sf::Text move{ Util::load_font() };
    sf::Text game_id_t{ Util::load_font() };
    sf::Text game_state{ Util::load_font() };

    int game_id{};
    int move_count{};

    Button_Names::Game_State internal_state{};
    M_P menu_properties{ ButtonMode::on };
};

class Exit_Menu : public sf::Drawable
{
    using M_P = Menu_Properties<BAS::Exit_Buttons, BAS::EMB>;
public:
    explicit  Exit_Menu(const General_Buttons& gb);

    auto operator = (Exit_Menu&&)
        -> Exit_Menu & = delete;

    operator bool() const { return static_cast<bool>(menu_properties.mode); }

    auto clicked_button() & -> std::span<BAS::EMB>& { return menu_properties.spn; }
    auto buttons() & -> BAS::Exit_Buttons& { return menu_properties.state_buttons; }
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
    using M_P = Menu_Properties<BAS::Confirmation_Buttons, BAS::CMB>;
public:
    explicit Confirmation_Menu(const General_Buttons& gb, sf::Sprite& tb
        , const sf::RenderWindow& rws);

    auto operator = (Confirmation_Menu&&)
        -> Confirmation_Menu & = delete;

    operator bool() const { return static_cast<bool>(menu_properties.mode); }

    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    auto clicked_button() & -> std::span<BAS::CMB>& { return menu_properties.spn; }
    auto buttons() & -> BAS::Confirmation_Buttons& { return menu_properties.state_buttons; }
    auto state() & -> ButtonMode& { return menu_properties.mode; };

    auto state_manager(Component_Manager& c_m, Exit_Menu& em
        , Game_State_Menu& gsm, Menu_Manager& mm) & ->void;

    auto text_box() & -> Text_Box& { return internal_text_box; }
private:
    Text_Box internal_text_box;
    M_P menu_properties;
};

struct Record
{
    Record(int id, int mov, const std::string& name
        , std::string_view time);

    int game_id{};
    int moves{};

    std::string alias;
    std::string elapsed_time;
    std::string  state{ get_labels().states[static_cast<int>
       (Button_Names::Game_State::win)].substr(22,4) };
};

struct Queries
{
    std::array<std::string, 3> queries = {
        std::format(
        "CREATE TABLE IF NOT EXISTS LEADERBOARD("
        "alias TEXT NOT NULL,"
        "game_id INTEGER PRIMARY KEY UNIQUE,"
        "game_state TEXT NOT NULL,"
        "elapsed_time TEXT NOT NULL,"
        "local_time TEXT NOT NULL)")

        ,std::format("SELECT *"
        "FROM leaderboard"
        "ORDER BY local_time DESC")

       ,std::format(
        "INSERT INTO leaderboard"
        "VALUES({},{},{},{}, {}")
    };
};

class Database_Manager : public sf::Drawable
{
    using M_P = Menu_Properties<BAS::Database_Buttons, BAS::DBB>;
public:
    Database_Manager();  ///Create the table here.. evaluate it against exists table SQLlite command

    auto operator = (Database_Manager&&)
        -> Database_Manager & = delete;

    operator bool() const { return static_cast<bool>(menu_properties.mode); };

    auto state() & -> ButtonMode& { return menu_properties.mode; };
    auto clicked_button() & -> std::span<BAS::DBB>& { return menu_properties.spn; }
    auto connection()const& -> sqlite3** { return conn.get(); }
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
private:
    sf::Sprite text_box{ default_texture() };
    M_P menu_properties;
    std::unique_ptr<sqlite3*> conn;
    std::vector<Record> recs;
};

auto read(Database_Manager& dbm) -> void;
auto write(const Database_Manager& dbm, const Record& r) -> void;

class Input_Menu : public sf::Drawable
{
    using M_P = Menu_Properties<BAS::Input_Buttons, BAS::IMB>;
public:
    explicit Input_Menu(const General_Buttons& gb, sf::Sprite& tb
        , const sf::RenderWindow& rw);

    auto operator = (Input_Menu&&)
        -> Input_Menu & = delete;

    operator bool() const { return static_cast<bool>(menu_properties.mode); }

    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    auto clicked_button() & -> std::span<BAS::IMB>& { return menu_properties.spn; }
    auto buttons() & -> BAS::Input_Buttons& { return menu_properties.state_buttons; }
    auto state() & -> ButtonMode& { return menu_properties.mode; }

    auto state_manager(Component_Manager& cm, Menu_Manager& mm
        , const Game_State_Menu& gsm, const Time_Status& ts
        , const Database_Manager& dbm) & ->void;

    auto text_box() & -> Input_Box& { return internal_text_box; }
private:
    Input_Box internal_text_box;
    M_P menu_properties;
};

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
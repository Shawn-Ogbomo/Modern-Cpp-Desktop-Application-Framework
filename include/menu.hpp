#ifndef MENU_HPP
#define MENU_HPP

#include <SFML/Graphics.hpp>
#include <SFML/System/Clock.hpp>

#include <format>
#include <ranges>
#include <string>
#include <vector>
#include <memory>

#include "../include/button.hpp"
#include "../include/directory_manager.hpp"
#include "../include/random_number_gen.hpp"
#include "../include/sqlite3.h"
#include "../include/state.hpp"
#include "../include/text_box.hpp"
#include "../include/texture_manager.hpp"
#include "../include/time_status.hpp"

class Component_Manager;
class Menu_Manager;

namespace Button_Aliases_Constants
{
    constexpr auto limit = 2;
    constexpr auto record_limit = 30;
    constexpr auto query_limit = 4;

    using CMB = Button <Button_Names::Confirm>;
    using IMB = Button <Button_Names::Confirm_Input>;
    using GSB = Button <Button_Names::Game_State>;
    using EMB = Button < Button_Names::Exit>;
    using DMB = Button <Button_Names::General>;

    using Game_State_Buttons = std::array<GSB, limit>;
    using Confirmation_Buttons = std::array<CMB, limit>;
    using Exit_Buttons = std::array<EMB, limit>;
    using Input_Buttons = std::array<IMB, limit>;
    using Database_Buttons = std::array<DMB, limit + 1>;
};

namespace BAS = Button_Aliases_Constants;
namespace rng = std::ranges;

class Record
{
public:
    Record(int id, int mov, std::string_view name
        , std::string_view elapsed_t, std::string_view local_t);

    explicit operator int() const { return game_id(); }

    explicit operator std::string() const
    {
        return std::format("{},{},{},{},{}", alias(), game_id(), state()
            , elapsed_time(), local_time());
    }

    auto game_id() const& -> int { return internal_game_id; }
    auto moves() const& -> int { return internal_moves; }
    auto alias() const& -> std::string_view { return internal_alias; }
    auto elapsed_time() const& -> std::string_view { return internal_elapsed_time; }
    auto local_time() const& -> std::string_view { return internal_local_time; }
    auto state() const& -> std::string_view { return internal_state; }
private:
    int internal_game_id{};
    int internal_moves{};

    std::string internal_alias;
    std::string internal_elapsed_time;
    std::string internal_local_time;
    std::string  internal_state{ get_labels().states[static_cast<int>
       (Button_Names::Game_State::win)].substr(23,3) };
};

inline  const auto& disconnect = [](sqlite3** connection) ->void
    {
        sqlite3_close(*connection);
        delete connection;
    };

inline  const auto& finalize = [](sqlite3_stmt** queries) ->void
    {
        for (auto i = 0; i < BAS::query_limit; ++i)
        {
            sqlite3_finalize(queries[i]);
        }

        delete[] queries;
    };

class Database
{
public:
    Database();

    Database(Database&&) = default;

    auto operator = (Database&&)
        -> Database & = default;

    auto full()const& -> bool { return recs.size() == BAS::record_limit; }
    auto connection() const& -> sqlite3** { return conn.get(); }
    auto statements() const& -> sqlite3_stmt** { return queries.get(); }
    auto records() const& ->const std::deque<Record>& { return recs; }
    auto records() & ->std::deque<Record>& { return recs; }
private:
    std::deque<Record> recs;
    std::unique_ptr<sqlite3*, decltype(disconnect)> conn;
    std::unique_ptr<sqlite3_stmt*, decltype(finalize)> queries;
    std::array<std::string, 3> query_strings;
};

auto write(Database& db, Record&& r) -> void;

class Database_Menu : public sf::Drawable
{
    using M_P = Menu_Properties<BAS::Database_Buttons, BAS::DMB>;
public:
    explicit  Database_Menu(const Database& db
        , const General_Buttons& gb_textures);

    Database_Menu(Database_Menu&&) = delete;
    auto operator = (Database_Menu&&) = delete;

    operator bool() const { return static_cast<bool>(menu_properties.mode); };

    auto state() & -> ButtonMode& { return menu_properties.mode; };
    auto clicked_button() & -> std::span<BAS::DMB>& { return menu_properties.spn; }
    auto state_manager(Menu_Manager& mm) & ->void;
    auto buttons() & -> BAS::Database_Buttons& { return menu_properties.state_buttons; }
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
private:
    sf::Text heading{ Util::load_font() };
    std::span<const std::deque<Record>> recs;
    M_P menu_properties;
    Page current_page{ Page::one };
};

class Game_State_Menu : public sf::Drawable
{
    using M_P = Menu_Properties<BAS::Game_State_Buttons, BAS::GSB>;
public:
    explicit  Game_State_Menu(const General_Buttons& gb, const Database& db);

    Game_State_Menu(Game_State_Menu&&) = delete;
    auto operator = (Game_State_Menu&&) = delete;

    auto operator()(const std::ranges::ref_view<BAC::Piles> piles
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

    Exit_Menu(Exit_Menu&&) = delete;
    auto operator = (Exit_Menu&&) = delete;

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
    explicit Confirmation_Menu(const General_Buttons& gb, sf::Sprite& text_box
        , const sf::RenderWindow& rws);

    Confirmation_Menu(Confirmation_Menu&&) = delete;
    auto operator = (Confirmation_Menu&&) = delete;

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

class Input_Menu : public sf::Drawable
{
    using M_P = Menu_Properties<BAS::Input_Buttons, BAS::IMB>;
public:
    explicit Input_Menu(const General_Buttons& gb, sf::Sprite& tb
        , const sf::RenderWindow& rw);

    Input_Menu(Input_Menu&&) = delete;
    auto operator = (Input_Menu&&) = delete;

    operator bool() const { return static_cast<bool>(menu_properties.mode); }

    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    auto clicked_button() & -> std::span<BAS::IMB>& { return menu_properties.spn; }
    auto buttons() & -> BAS::Input_Buttons& { return menu_properties.state_buttons; }
    auto state() & -> ButtonMode& { return menu_properties.mode; }

    auto state_manager(Component_Manager& cm, Menu_Manager& mm
        , const Game_State_Menu& gsm, const Time_Status& ts
        , Database& db) & ->void;

    auto text_box() & -> Input_Box& { return internal_text_box; }
private:
    Input_Box internal_text_box;
    M_P menu_properties;
};

template<typename T>
concept Is_Menu = (std::same_as<T, Exit_Menu>
    || std::same_as<T, Game_State_Menu>
    || std::same_as<T, Confirmation_Menu>
    || std::same_as<T, Input_Menu>
    || std::same_as<T, Database_Menu>);

auto configure_buttons(std::string_view sv1, std::string_view sv2,
    Container_Confirm_Button auto& state_buttons, const General_Buttons& gb,
    Is_Text_Box auto& text_box, B_N::Is_Confirm_Enum auto button) -> void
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
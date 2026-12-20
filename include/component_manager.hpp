#ifndef COMPONENT_MANAGER_HPP
#define COMPONENT_MANAGER_HPP

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>

#include <span>

#include "../include/board.hpp"
#include "../include/music_player.hpp"
#include "../include/menu.hpp"

template <typename T>
concept Is_Component = Is_Menu<T>
    || Is_Music_Player<T>;

template <typename T> 
using component_type = std::remove_cvref_t<decltype(std::declval<T>()[0])>;

template <typename T>
concept Contains_Component = 
  std::same_as<component_type<T>, BAS::EMB>
      || std::same_as<component_type<T>, BAS::CMB>
      || std::same_as<component_type<T>, BAS::GSB>
      || std::same_as<component_type<T>, BAS::DMB>
      || std::same_as<component_type<T>, BAS::IMB>
      || std::same_as<component_type<T>, MPAC::MB>;

class Component_Manager
{
public:
    Component_Manager(std::span<Board> bs
        , std::span<sf::Clock> cs, std::span<Music_Player> mps)
        : board{ bs }, cl{ cs }, mp{ mps }
    {}

    Component_Manager(Component_Manager&&) = delete;
    auto operator = (Component_Manager&&) = delete;

    auto enable_clock() const& ->void;
    auto enable_board() const& ->void;
    auto enable_music_player() const& ->void;

    auto disable_clock() const& -> void;
    auto disable_board() const& -> void;
    auto disable_music_player() const& -> void;
private:
    std::span<Board> board;
    std::span<sf::Clock> cl;
    std::span<Music_Player> mp;
};

auto enable_components(Component_Manager& cm) -> void;
auto disable_components(Component_Manager& cm) -> void;

class Menu_Manager
{
public:
    Menu_Manager(std::span<Exit_Menu>ems, std::span<Game_State_Menu> gsms
        , std::span<Confirmation_Menu> cms, std::span<Input_Menu> ims
        , std::span<Database_Menu>dms, std::span<sf::RenderWindow>rws, std::span<bool>bsas)
        : em{ ems }, gsm{ gsms }, cm{ cms }, im{ ims }
        , dm{ dms }, app_state{ bsas }, rw{ rws }
    {}

    Menu_Manager(Menu_Manager&&) = delete;
    auto operator = (Menu_Manager&&) = delete;

    auto enable_exit_menu() const& ->void;
    auto enable_game_state_menu()const& ->void;
    auto enable_confirmation_menu()const& ->void;
    auto enable_input_menu() const& ->void;
    auto enable_database_menu() const& -> void;

    auto disable_exit_menu() const& -> void;
    auto disable_game_state_menu() const& -> void;
    auto disable_input_menu() const& -> void;
    auto disable_confirmation_menu() const& -> void;
    auto disable_database_menu() const& -> void;

    auto restart_game() & -> void;
    auto close_window()const& ->void;
private:
    std::span<Exit_Menu> em;
    std::span<Game_State_Menu>gsm;
    std::span<Confirmation_Menu>cm;
    std::span<Input_Menu>im;
    std::span<Database_Menu> dm;
    std::span<bool> app_state;
    std::span<sf::RenderWindow>rw;
};

auto disable_menus(Menu_Manager& mm) -> void;
auto disable_confirmation_menus(Menu_Manager& mm) -> void;

#endif // COMPONENT_MANAGER_HPP
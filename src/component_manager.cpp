#include "../include/component_manager.hpp"
#include "../include/menu.hpp"

namespace B_N = Button_Names;

Component_Manager::Component_Manager(std::span<Board> bs
    , std::span<sf::Clock> cs, std::span<Music_Player> mps)
    : board{ bs }, cl{ cs }, mp{ mps }
{
    enable_components(*this);
}

auto Component_Manager::enable_clock() const& ->void
{
    cl.front().start();
}

auto Component_Manager::enable_music_player() const& ->void
{
    mp.front().state() = ButtonMode::on;
}

auto Component_Manager::enable_board() const& ->void
{
    board.front().state() = ButtonMode::on;
}

auto enable_components(Component_Manager& cm) -> void
{
    cm.enable_clock();
    cm.enable_board();
    cm.enable_music_player();
}

auto Component_Manager::disable_clock() const& -> void
{
    cl.front().stop();
}

auto Component_Manager::disable_board() const& -> void
{
    board.front().state() = ButtonMode::off;
}

auto Component_Manager::disable_music_player() const& -> void
{
    mp.front().state() = ButtonMode::off;
}

auto disable_components(Component_Manager& cm) -> void
{
    cm.disable_clock();
    cm.disable_board();
    cm.disable_music_player();
}

auto::Menu_Manager::enable_exit_menu()const& ->void
{
    em.front().state() = ButtonMode::on;
}

auto::Menu_Manager::enable_game_state_menu()const& ->void
{
    gsm.front().state() = ButtonMode::on;
}

auto Menu_Manager::enable_input_menu() const& ->void
{
    im.front().state() = ButtonMode::on;
    im.front().text_box().field().caret().timer().start();
}

auto::Menu_Manager::enable_confirmation_menu()const& ->void
{
    cm.front().state() = ButtonMode::on;

    if (const auto& quit = em.front().buttons().back())
    {
        cm.front().text_box().prompt()
            .setString((get_prompts().labels.front()));
        return;
    }

    else if (gsm.front().status() == B_N::Game_State::win)
    {
        constexpr auto log_database = 1;

        cm.front().text_box().prompt()
            .setString(get_prompts()
                .labels[log_database]);
    }
}

auto Menu_Manager::enable_database_menu() const& -> void
{
    dm.front().state() = ButtonMode::on;
}

auto enable_menus(Menu_Manager& mm) -> void
{
    mm.enable_exit_menu();
    mm.enable_game_state_menu();
}

auto disable_menus(Menu_Manager& mm) -> void
{
    mm.disable_exit_menu();
    mm.disable_game_state_menu();
}

auto Menu_Manager::disable_exit_menu() const& -> void
{
    em.front().state() = ButtonMode::off;
}

auto Menu_Manager::disable_game_state_menu() const& -> void
{
    gsm.front().state() = ButtonMode::off;
}

auto Menu_Manager::disable_confirmation_menu() const& -> void
{
    cm.front().state() = ButtonMode::off;
}

auto Menu_Manager::disable_input_menu() const& ->void
{
    im.front().state() = ButtonMode::off;
    im.front().text_box().field().caret().timer().stop();
}

auto Menu_Manager::disable_database_menu() const& -> void
{
    dm.front().state() = ButtonMode::off;
}

auto disable_confirmation_menus(Menu_Manager& mm) -> void
{
    mm.disable_confirmation_menu();
    mm.disable_input_menu();
}

auto Menu_Manager::restart_game() & ->void
{
    em.front().restart() = true;
}

auto Menu_Manager::close_window() const& ->void
{
    app_state.front() = false;
    rw.front().close();
}
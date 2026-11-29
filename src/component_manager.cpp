#include "../include/component_manager.hpp"
#include "../include/menu.hpp"

namespace B_N = Button_Names;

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

auto::Menu_Manager::enable_confirmation_menu()const& ->void
{
    cm.front().state() = ButtonMode::on;

    if (const auto& quit = em.front().buttons().back())
    {
        cm.front().text_box().state() = ButtonMode::on;

        cm.front().text_box().prompt()
            .setString((get_prompts().labels.front()));
        return;
    }

    else if (gsm.front().status() == B_N::Game_State::win)
    {
        if (const auto& yes = cm.front().buttons().back())
        {
            im.front().state() = ButtonMode::on;
            im.front().text_box().state() = ButtonMode::on;

            im.front().text_box().prompt()
                .setString((get_prompts().labels.back()));

            im.front().text_box().field().caret().timer().start();
            return;
        }

        if (const auto& no = cm.front().buttons().front())
        {
            em.front().buttons().back().contents.setting = ButtonMode::off;
            disable_confirmation_menu();
            enable_exit_menu();
            return;
        }

        cm.front().text_box().state() = ButtonMode::on;

        cm.front().text_box().prompt()
            .setString(get_prompts()
                .labels[1]);
    }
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
    mm.disable_confirmation_menu();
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

auto disable_confirmation_menus(Menu_Manager& mm) -> void
{
    mm.disable_confirmation_menu();
    mm.disable_text_box();
    mm.disable_text_box_input();
}

auto Menu_Manager::disable_text_box() const& ->void
{
    cm.front().text_box().state() = ButtonMode::off;
}

auto Menu_Manager::disable_text_box_input() const& ->void
{
    im.front().text_box().state() = ButtonMode::off;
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
#include <format>
#include <string>

#include "../include/menu.hpp"

namespace B_N = Button_Names;
namespace rng = std::ranges;
namespace BAS = Button_Aliases_Constants;

using namespace std::string_view_literals;
using namespace std::string_literals;

Game_State_Menu::Game_State_Menu(const General_Buttons& gb, const Database_Manager& dbm)
    : internal_state{ B_N::Game_State::playing }, game_id{ unique_num(100'000,999'999
        ,dbm.records()) }
{
    menu_properties.state_buttons.front()
        = { gb.textures(),B_N::Game_State::paused,{ 417,800 }, "Pause" };

    menu_properties.state_buttons.back()
        = { gb.textures(),B_N::Game_State::playing,{ 502,800 }, "Resume" };

    game_id_t.setCharacterSize(26);
    game_id_t.setPosition({ 0, 790 });
    game_id_t.setFillColor(TBAC::peach_beige);
    game_id_t.setString(std::format("Game Id{:>12}{:>7}", ':', game_id));

    move.setCharacterSize(26);

    move.setPosition({ 0, 842 });
    move.setFillColor(TBAC::peach_beige);
    move.setString(std::format("Move{:>16}{:>2}", ':', move_count));

    game_state.setCharacterSize(26);
    game_state.setPosition({ 0, 816 });
    game_state.setFillColor(TBAC::peach_beige);

    game_state.setString(get_labels().states[static_cast<int>
        (B_N::Game_State::playing)]);
}

auto Game_State_Menu::operator()(const rng::ref_view<std::deque<Card>> p
    , Component_Manager& cm, Menu_Manager& mm) -> void
{
    if (move_count == BAC::cards_pile * BAC::total_piles) [[unlikely]]
    {
        update_game_state(B_N::Game_State::win, cm, mm);
        return;
    }

    if (const auto num_kings = rng::count_if(p, Lose_Condition()); num_kings
        == BAC::cards_pile)
    {
        update_game_state(B_N::Game_State::lose, cm, mm);
    }
}

auto Game_State_Menu::operator++() & -> const Game_State_Menu&
{
    ++move_count;

    move_count > 9
        ? move.setString(std::format("Move{:>16}{:>3}", ':', move_count))
        : move.setString(std::format("Move{:>16}{:>2}", ':', move_count));

    return *this;
}

void Game_State_Menu::draw(sf::RenderTarget& target
    , sf::RenderStates states) const
{
    target.draw(game_id_t);
    target.draw(move);
    target.draw(game_state);
    target.draw(menu_properties.state_buttons.front());
    target.draw(menu_properties.state_buttons.back());
}

auto Game_State_Menu::update_game_state(B_N::Game_State g_state
    , Component_Manager& cm, Menu_Manager& mm) & -> void
{
    internal_state = g_state;

    game_state.setString(get_labels()
        .states[static_cast<int>(internal_state)]);

    switch (internal_state)
    {
    case B_N::Game_State::playing:
        enable_components(cm);
        mm.enable_game_state_menu();
        mm.enable_exit_menu();
        break;
    case B_N::Game_State::paused:
        disable_components(cm);
        mm.enable_game_state_menu();
        mm.enable_exit_menu();
        break;
    case B_N::Game_State::win:
        disable_components(cm);
        disable_menus(mm);
        mm.enable_confirmation_menu();
        break;
    case B_N::Game_State::lose:
        disable_components(cm);
        disable_menus(mm);
        mm.enable_exit_menu();
        break;
    }
}

auto Game_State_Menu::Lose_Condition::operator()(const Card& card)const ->bool
{
    return card.rank() == Rank_Lib::Rank::king &&
        card.state() == Card_State::face_up;
}

Exit_Menu::Exit_Menu(const General_Buttons& gb)
{
    menu_properties.state_buttons.front()
        = { gb.textures(), B_N::Exit::restart,{ 5, 0 }, "Reset" };

    menu_properties.state_buttons.back()
        = { gb.textures(), B_N::Exit::quit,{ 5, 40 }, "Quit" };
}

auto Exit_Menu::state_manager(Component_Manager& cm
    , Menu_Manager& mm) & ->void
{
    if (const auto& reset = menu_properties.state_buttons.front())
    {
        mm.restart_game();
        return;
    }

    disable_components(cm);
    disable_menus(mm);
    mm.enable_confirmation_menu();
}

void Exit_Menu::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    target.draw(menu_properties.state_buttons.front());
    target.draw(menu_properties.state_buttons.back());
}

Confirmation_Menu::Confirmation_Menu(const General_Buttons& gb, sf::Sprite& tb
    , const sf::RenderWindow& rws)
    : internal_text_box{ get_prompts().labels.front(),tb, rws }
{
    const auto dimensions_textbox = sf::Vector2f{ tb.getGlobalBounds().size };

    configure_buttons("No"sv, "Yes"sv, menu_properties.state_buttons
        , gb, internal_text_box, B_N::Confirm::no);
}

void Confirmation_Menu::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    if (menu_properties.mode == ButtonMode::on)
    {
        target.draw(internal_text_box);
        target.draw(menu_properties.state_buttons.front());
        target.draw(menu_properties.state_buttons.back());
    }
}

auto confirm_log_database(BAS::Confirmation_Buttons::iterator button, Component_Manager& cm
    , Menu_Manager& mm) -> void
{
    if (button->contents.name == B_N::Confirm::yes)
    {
        mm.enable_input_menu();
        return;
    }

    disable_menus(mm);
    disable_components(cm);
    mm.enable_exit_menu();
}

auto confirm_quit(BAS::Confirmation_Buttons::iterator button, Component_Manager& cm
    , Exit_Menu& em, Game_State_Menu& gsm, Menu_Manager& mm) -> void
{
    if (button->contents.name == B_N::Confirm::no)
    {
        em.buttons().back().contents.setting = ButtonMode::off;
        mm.enable_exit_menu();

        if (gsm.status() != B_N::Game_State::win)
        {
            gsm.update_game_state(gsm.status(), cm, mm);
        }

        return;
    }

    mm.close_window();
}

auto Confirmation_Menu::state_manager(Component_Manager& cm, Exit_Menu& em,
    Game_State_Menu& gsm, Menu_Manager& mm) & ->void
{
    disable_confirmation_menus(mm);

    const auto& clicked_button = [&, this](const auto& b) -> bool
        { return b; };

    auto found_button = rng::find_if(menu_properties.state_buttons
        , clicked_button);

    em.buttons().back()
        ? confirm_quit(found_button, cm, em, gsm, mm)
        : confirm_log_database(found_button, cm, mm);
}

auto parse_elapsed(std::string_view& target) -> std::string
{
    auto s = std::string{ target };

    if (const auto erased_characters = std::erase_if(s, [](char c) {
        return std::isalpha(c) || isspace(c); }))
    {
        return s.substr(1, s.size());
    }

    return s;
}

Record::Record(int id, int mov, std::string_view name, std::string_view elapsed_t
    , std::string_view local_t) : game_id{ id }, moves{ mov }, alias{ name }
    , elapsed_time{ parse_elapsed(elapsed_t) }, local_time{ local_t }
{
    if (alias.size() != TBAC::character_limit || elapsed_time.empty()
        || game_id <= 99999 || game_id > 999999
        || moves != BAC::cards_pile * BAC::total_piles)
    {
        throw std::invalid_argument{ "Invalid record...\n" };
    }
}

Input_Menu::Input_Menu(const General_Buttons& gb, sf::Sprite& tb
    , const sf::RenderWindow& rws) : internal_text_box{ get_prompts().labels.back(),tb,
    rws, sf::RectangleShape{} }
{
    configure_buttons("Cancel"sv, "OK"sv, menu_properties.state_buttons
        , gb, internal_text_box, B_N::Confirm_Input::cancel);
}

auto Input_Menu::state_manager(Component_Manager& cm, Menu_Manager& mm
    , const Game_State_Menu& gsm, const Time_Status& ts
    , const Database_Manager& dbm) & ->void
{
    if (const auto& cancel = buttons().front(); cancel)
    {
        text_box().field().clear();
        disable_components(cm);
        disable_menus(mm);
        disable_confirmation_menus(mm);
        mm.enable_exit_menu();
        return;
    }

    try
    {
        Record r{ gsm.id(),gsm.moves()
        ,text_box().field().value().getString().toAnsiString()
        ,ts.elapsed_time.getString().toAnsiString()
            , Util::date_time().erase(0,6) };

        write(dbm, r);
    }
    catch (const std::invalid_argument&)
    {
        disable_menus(mm);
        mm.enable_input_menu();

        text_box().field().clear();
        text_box().field().caret().symbol()
            .setPosition(TBAC::caret_start_pos);
        return;
    }

    disable_menus(mm);
    /// TODO: Enable the database menu
    //enable_database_menu();
}

void Input_Menu::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    if (menu_properties.mode == ButtonMode::on)
    {
        target.draw(internal_text_box);
        target.draw(menu_properties.state_buttons.front());
        target.draw(menu_properties.state_buttons.back());
    }
}

Database_Manager::Database_Manager() :conn{ std::make_unique<sqlite3*>() }
{
    if (const auto fail = sqlite3_open("../../../../data/data.db", &(*conn)); fail)
    {
        throw std::invalid_argument{ "Invalid File...\n" };
    }

    const auto& create_table = [&, this]
        {
            const auto create = std::format(
                "CREATE TABLE IF NOT EXISTS leaderboard("
                "alias TEXT NOT NULL,"
                "game_id INTEGER PRIMARY KEY UNIQUE,"
                "game_state TEXT NOT NULL,"
                "moves INTEGER NOT NULL,"
                "elapsed_time TEXT NOT NULL,"
                "local_time TEXT NOT NULL)");

            sqlite3_stmt* create_query{};

            sqlite3_prepare_v2(*conn, create.c_str(), -1
                , &create_query, nullptr);

            sqlite3_step(create_query);
            sqlite3_finalize(create_query);
        };

    const auto& read = [&, this]
        {
            const auto select_sort = std::format(
                "SELECT *"
                "FROM leaderboard "
                "ORDER BY local_time DESC");

            sqlite3_stmt* select_sort_query{};

            sqlite3_prepare_v2(*conn, select_sort.c_str(), -1
                , &select_sort_query, nullptr);

            sqlite3_step(select_sort_query);

            const auto count
                = "SELECT COUNT(*) FROM leaderboard"s;

            sqlite3_stmt* count_query{};

            sqlite3_prepare_v2(*conn, count.c_str(), -1
                , &count_query, nullptr);
            sqlite3_step(count_query);

            auto fields = std::array<std::string_view, 6>{};

            const auto cols = sqlite3_column_count(select_sort_query);
            const auto row_limit = sqlite3_column_int(count_query, 0);

            for (auto i = 0; i < row_limit; ++i)
            {
                for (auto j = 0; j < cols; ++j)
                {
                    const auto field = sqlite3_column_text(select_sort_query, j);
                    fields[j] = (reinterpret_cast<const char*>(field));
                }

                const auto& [alias, game_id, game_state, moves
                    , elapsed_t, local_t] = fields;

                recs.push_back({ Util::s_to_i(game_id.data(), game_id.data()
                    + game_id.size()), Util::s_to_i(moves.data(), moves.data()
                        + moves.size()), alias, elapsed_t, local_t });

                sqlite3_step(select_sort_query);
            }

            sqlite3_finalize(count_query);
            sqlite3_finalize(select_sort_query);
        };

    create_table();
    read();
}

auto write(const Database_Manager& dbm, const Record& r) -> void
{
    ///TODO: If record limit exceeded, overwrite the oldest record with the new one
    ///max 30 records
    /// add new record to database

    sqlite3_stmt* insert_query{};

    ///TODO: Record limit not exceeded
    const auto insert = std::format(
        "INSERT INTO leaderboard "
        "VALUES('{}','{}','{}','{}','{}','{}')"
        , r.alias, r.game_id, r.state
        , r.moves, r.elapsed_time, r.local_time);

    ///TODO: Record limit exceeded
    const auto insert_full = std::format(
        "UPDATE leaederboard"
        " SET alias ='{}'"
        ",game_id ='{}'"
        ",game_state ='{}'"
        ",moves ='{}'"
        ",elapsed_time ='{}'"
        ",local_time = '{}'"
        " WHERE local_time = ( SELECT MIN(local_time)"
        "FROM leaderboard)"
        , r.alias, r.game_id, r.state, r.moves, r.elapsed_time, r.local_time);

    sqlite3_prepare_v2(*dbm.connection(), insert.c_str(), -1
        , &insert_query, nullptr);

    sqlite3_step(insert_query);
}

void Database_Manager::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    if (menu_properties.mode == ButtonMode::on)
    {
        const auto& mpsb = menu_properties.state_buttons;

        target.draw(text_box);
        target.draw(mpsb.front());

        target.draw(mpsb[static_cast<int>
            (B_N::General::up)]);

        target.draw(mpsb.back());
    }
}
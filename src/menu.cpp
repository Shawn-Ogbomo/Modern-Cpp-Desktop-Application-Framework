#include <format>
#include <string>

#include "../include/component_manager.hpp"

namespace fs = std::filesystem;
namespace B_N = Button_Names;
namespace rngv = std::ranges::views;

using namespace std::string_literals;
using namespace std::string_view_literals;

Game_State_Menu::Game_State_Menu(const General_Buttons& gb, const Database& db)
    : internal_state{ B_N::Game_State::playing }, game_id{ unique_num(100'000,999'999
        ,db.records()) }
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

auto Game_State_Menu::operator()(const rng::ref_view<BAC::Piles> piles
    , Component_Manager& cm, Menu_Manager& mm) -> void
{
    const auto& king_count = [](const auto& card) ->bool
        {
            return card.rank() == Rank_Lib::Rank::king &&
                card.state() == Card_State::face_up;
        };

    if (rng::count_if(piles.back().cards, king_count) == BAC::cards_pile)
    {
        const auto& lose_condition = [](const auto& pile) ->bool { return rng::any_of(pile.cards
            , [](const auto& card) {return card.state() == Card_State::face_down; }); };

        if (rng::any_of(piles.begin(), piles.end() - 1, lose_condition)) [[likely]]
        {
            update_game_state(B_N::Game_State::lose, cm, mm);
            return;
        }

        update_game_state(B_N::Game_State::win, cm, mm);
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
        disable_confirmation_menus(mm);
        mm.enable_confirmation_menu();
        break;
    case B_N::Game_State::lose:
        disable_components(cm);
        disable_menus(mm);
        disable_confirmation_menus(mm);
        mm.enable_exit_menu();
        break;
    }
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

Confirmation_Menu::Confirmation_Menu(const General_Buttons& gb, sf::Sprite& text_box
    , const sf::RenderWindow& rws)
    : internal_text_box{ get_prompts().labels.front(),text_box, rws }
{
    const auto dimensions_textbox = sf::Vector2f{ text_box.getGlobalBounds().size };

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

auto confirm_log_database(BAS::Confirmation_Buttons::const_iterator button
    , Component_Manager& cm, Menu_Manager& mm) -> void
{
    if (button->contents.name == B_N::Confirm::yes)
    {
        mm.enable_input_menu();
        return;
    }

    disable_menus(mm);
    disable_confirmation_menus(mm);
    disable_components(cm);
    mm.enable_exit_menu();
}

auto confirm_quit(BAS::Confirmation_Buttons::const_iterator button, Component_Manager& cm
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

auto found_button(const Container_Confirm_General_Buttons auto& buttons)
-> std::remove_cvref_t<decltype(buttons)>::const_iterator
{
    const auto& clicked_button = [](const auto& b) -> bool
        { return b; };

    return rng::find_if(buttons, clicked_button);
}

auto Confirmation_Menu::state_manager(Component_Manager& cm, Exit_Menu& em,
    Game_State_Menu& gsm, Menu_Manager& mm) & ->void
{
    disable_confirmation_menus(mm);

    const auto button = found_button(buttons());

    em.buttons().back()
        ? confirm_quit(button, cm, em, gsm, mm)
        : confirm_log_database(button, cm, mm);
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
    , std::string_view local_t) : internal_game_id{ id }, internal_moves{ mov }, internal_alias{ name }
    , internal_elapsed_time{ parse_elapsed(elapsed_t) }, internal_local_time{ local_t }
{
    if (internal_alias.size() != TBAC::character_limit || internal_elapsed_time.empty()
        || internal_game_id <= 99'999 || internal_game_id > 999'999
        /*    || internal_moves != BAC::total_piles * BAC::cards_pile*/)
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
    , Database& db) & ->void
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

        write(db, std::move(r));
    }

    catch (const std::invalid_argument&)
    {
        disable_menus(mm);
        disable_confirmation_menus(mm);
        mm.enable_input_menu();

        text_box().field().clear();
        text_box().field().caret().symbol()
            .setPosition(TBAC::caret_start_pos);
        return;
    }

    disable_menus(mm);
    disable_confirmation_menus(mm);
    mm.enable_database_menu();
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

Database_Menu::Database_Menu(const Database& db
    , const General_Buttons& gb) : recs{ &db.records(), db.records().size() }
{
    heading.setString("LEADERBOARD");
    heading.setFillColor(TBAC::peach_beige);
    heading.setPosition({ (150 + (700 - heading.getGlobalBounds().size.x) / 2) ,100 });
    heading.move({ 0,50 });

    auto up_button_pos = sf::Vector2f{ 367.5,700 };

    for (auto index = B_N::General{}; auto button : { "^"sv, "v"sv, "OK"sv })
    {
        menu_properties.state_buttons[static_cast<int>(index)]
            = { gb.textures(), index, up_button_pos , button };

        up_button_pos.x += 90.0f;

        ++index;
    }
}

auto write(Database& db, Record&& r) -> void
{
    const auto insert = std::format(
        "INSERT INTO leaderboard "
        "VALUES('{}','{}','{}','{}','{}','{}')"
        , r.alias(), r.game_id(), r.state()
        , r.moves(), r.elapsed_time(), r.local_time());

    const auto insert_full = std::format(
        "UPDATE leaderboard"
        " SET alias ='{}'"
        ",game_id ='{}'"
        ",game_state ='{}'"
        ",moves ='{}'"
        ",elapsed_time ='{}'"
        ",local_time = '{}'"
        " WHERE local_time = ( SELECT MIN(local_time)"
        "FROM leaderboard)"
        , r.alias(), r.game_id(), r.state(), r.moves(), r.elapsed_time(), r.local_time());

    constexpr auto query_pos = BAS::query_limit - 1;
    auto insert_query = &db.statements()[query_pos];

    const auto& query_string = [&]()-> const std::string&
        {
            if (db.full())
            {
                db.records().pop_back();
                return insert_full;
            }

            return insert;
        };

    sqlite3_prepare_v2(*db.connection(), query_string().c_str()
        , -1, insert_query, nullptr);

    db.records().push_front(std::move(r));
    sqlite3_step(*insert_query);
}

auto Database_Menu::state_manager(Menu_Manager& mm) & ->void
{
    const auto max_pages = [&, this]
        {
            const auto& total_recs = recs.front().size();

            if (total_recs <= 10)
            {
                return Page::one;
            }

            if (total_recs <= 20)
            {
                return Page::two;
            }

            return Page::three;
        };

    const auto& next_page = [&, this]
        {
            if (current_page < max_pages())
            {
                current_page = static_cast<Page>
                    (static_cast<int>(current_page) + 1);
            }
        };

    const auto& prev_page = [&, this]
        {
            if (current_page != Page::one)
            {
                current_page = static_cast<Page>(static_cast<int>(current_page)
                    - static_cast<int>(Page::one));
            }
        };

    switch (found_button(buttons())->contents.name)
    {
    case B_N::General::up:
        prev_page();
        break;
    case B_N::General::down:
        next_page();
        break;
    case B_N::General::ok:
        current_page = Page::one;
        mm.disable_database_menu();
        mm.enable_exit_menu();
        break;
    }
}

void Database_Menu::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    if (menu_properties.mode == ButtonMode::on)
    {
        sf::RectangleShape overlay{ { 1000,900 } };
        overlay.setFillColor(TBAC::slate_blue_transparent);

        target.draw(overlay);
        target.draw(heading);

        for (const auto& button : menu_properties.state_buttons)
        {
            target.draw(button);
        }

        const auto& page = [&, this]
            {
                const auto& total_recs = recs.front().size();
                auto recs_begin = recs.front().begin();
                constexpr auto max_lines = 10;

                switch (current_page)
                {
                case Page::one:
                    return rngv::counted(recs_begin, total_recs >= max_lines
                        ? max_lines : total_recs);
                case Page::two:
                    return rngv::counted(recs_begin + max_lines
                        , total_recs > max_lines * 2 ? total_recs - max_lines * 2 : total_recs - max_lines);
                case Page::three:
                    return rngv::counted(recs_begin + (max_lines * 2)
                        , total_recs - (max_lines * 2));
                }

                throw std::runtime_error{ "Page limit exceeded.\n" };
            };

        auto offset_y = 200.0f;

        [[maybe_unused]] auto [unused, openning_line]
            = *pages.find(current_page);

        for (const auto& record : page())
        {
            auto rec = sf::Text{ Util::load_font()
                , std::format("{}: {}" ,openning_line,static_cast<std::string>(record)) };

            rec.setFillColor(TBAC::peach_beige);
            rec.setCharacterSize(25);
            rec.setPosition({ (150 + (700 - rec.getGlobalBounds().size.x) / 2),offset_y });

            target.draw(rec);

            auto line_pos = rec.getGlobalBounds().position.y
                + rec.getGlobalBounds().size.y + 20.0f;

            offset_y = line_pos;
            ++openning_line;
        }
    }
}

auto initialize() -> std::array<std::string, 3>
{
    return  { { std::format(
             "CREATE TABLE IF NOT EXISTS leaderboard("
             "alias TEXT NOT NULL,"
             "game_id INTEGER PRIMARY KEY UNIQUE,"
             "game_state TEXT NOT NULL,"
             "moves INTEGER NOT NULL,"
             "elapsed_time TEXT NOT NULL,"
             "local_time TEXT NOT NULL)")

    ,{ std::format(
             "SELECT * "
             "FROM leaderboard "
             "ORDER BY local_time DESC") }

         ,{ "SELECT COUNT(*) FROM leaderboard"s }
    } };
}

Database::Database() : conn{ new sqlite3* {},disconnect },
queries{ new sqlite3_stmt * [BAS::query_limit] {},finalize }, query_strings{ initialize() }
{
    const auto p = fs::path{ "/Dev/clock_solitaire/data/data.db" };

    if (const auto fail = sqlite3_open(p.string().c_str()
        , &(*conn)); fail)
    {
        throw std::invalid_argument{ std::format("The path: {} : Does not exist.\n"
            ,p.string()) };
    }

    for (auto index = 0; auto& query_string : query_strings)
    {
        sqlite3_prepare(*conn, query_string.c_str(), -1
            , &queries.get()[index], nullptr);

        sqlite3_step(queries.get()[index]);

        ++index;
    }

    auto fields = std::array<std::string_view, 6>{};

    constexpr auto select_sort = 1;
    constexpr auto count = 2;

    const auto cols = sqlite3_column_count(queries.get()[select_sort]);
    const auto row_limit = sqlite3_column_int(queries.get()[count], 0);

    for (auto i = 0; i < row_limit; ++i)
    {
        for (auto j = 0; j < cols; ++j)
        {
            const auto field = sqlite3_column_text(queries.get()[select_sort], j);
            fields[j] = (reinterpret_cast<const char*>(field));
        }

        const auto& [alias, game_id, game_state, moves
            , elapsed_t, local_t] = fields;

        recs.push_back({ Util::s_to_i(game_id.data(), game_id.data()
    + game_id.size()), Util::s_to_i(moves.data(), moves.data()
        + moves.size()), alias, elapsed_t, local_t });

        sqlite3_step(queries.get()[select_sort]);
    }
}
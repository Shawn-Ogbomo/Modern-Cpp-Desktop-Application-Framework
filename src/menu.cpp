#include <format>

#include "../include/menu.hpp"

namespace B_N = Button_Names;
namespace rng = std::ranges;
namespace BAS = Button_Aliases_Constants;

using namespace std::string_view_literals;

Game_State_Menu::Game_State_Menu(const General_Buttons& gb)
    : internal_state{ B_N::Game_State::playing }
{
    game_id = Random_Number_Gen{ 100'000,999'999 }.random_number();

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

    auto erased = std::erase_if(s, [](char c) {
        return std::isalpha(c) || isspace(c);
        });

    return s.substr(1, s.size());
}

Record::Record(int id, int mov, const std::string& name
    , std::string_view time) : game_id{ id }, moves{ mov },
    alias{ name }, elapsed_time{ parse_elapsed(time) }
{
    if (alias.size() != TBAC::character_limit || elapsed_time.empty()
        || game_id <= 99999 || game_id > 999999 /*    || moves != 52*/)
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
    ///TODO: Why do I need to an toansistring here?

    try
    {
        Record r{ gsm.id(),gsm.moves()
        ,text_box().field().value().getString().toAnsiString()
        ,ts.elapsed_time.getString().toAnsiString() };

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
    /// TODO: open a database connection
    /// Create a table, if it exists sqlite won't create it.
    /// Try implementing a user-defined delete to avoid calling close() on the database connection explicitly.

    ///TODO: Don't use a raw path for parameter 1.
    if (const auto fail = sqlite3_open("../../../../data/data.db", &(*conn)); fail)
    {
        /// TODO:Throw an exception...
        /// Provide a meaningful diagnostic. Use std::Path
        throw std::invalid_argument{ "Invalid File...\n" };
    }

    ///TODO: Prepare SQLite commands by converting them to byte code before use.
    const auto create_query = std::format(
        "CREATE TABLE IF NOT EXISTS LEADERBOARD("
        "alias TEXT NOT NULL,"
        "game_id INTEGER PRIMARY KEY UNIQUE,"
        "game_state TEXT NOT NULL,"
        "moves TEXT NOT NULL,"
        "elapsed_time TEXT NOT NULL,"
        "local_time TEXT NOT NULL)");

    const auto read_query = std::format(
        "SELECT *"
        "FROM leaderboard"
        "ORDER BY local_time DESC");

    ///Construct a query to read, write, and sort by date -- order by.
    /// with write if the database is full -- 20 records, overwrite the oldest record
    /// create another query to sort the database by date.
    /// Date should be YY/MM/DD it will be easier to sort this way -- year num, month num 00 Jan is 1st since it is 01
    ///Dec is last since it is 12
    ///write your query to the database using your time status local time to help then parse it?

    ///When writing a record to database validate the alias against duplicates.

    ///Create a function to store all of your queries, compile, and execute them.

    ///Create query is compiled here.
    sqlite3_stmt* converted_create_query{};

    ///End of last query goes here,
    const char** nothing{};

    /// Returns 26. The if file is empty and not in SQLite format.
    /// Don't create the file yourself.

    sqlite3_prepare_v2(*conn, create_query.c_str(), -1, &converted_create_query, nothing);

    /// Executes query and advances the pointer.
    sqlite3_step(converted_create_query);
}

auto read(Database_Manager& dbm) -> void
{
    /// TODO: SELECT ALL FROM TABLE
    /// Order by date greatest to least descending by date
    /// get them into the vector recs
}

auto write(const Database_Manager& dbm, const Record& r) -> void
{
    ///TODO: If record limit exceeded, overwrite the oldest record with the new one
    ///max 20 records
    /// add new record to database
    /// container of recs needs to be sorted by date as well before displaying
    /// sort the recs before reading

    ///Created query is compiled here.
    sqlite3_stmt* converted_query{};

    ///End of last query goes here,
    const char** nothing{};

    ///TODO: Record limit not exceeded
    const auto write_query = std::format(
        "INSERT INTO LEADERBOARD "
        "VALUES('{}','{}','{}','{}','{}', datetime('now', 'localtime'))"
        , r.alias, r.game_id, r.state, r.moves, r.elapsed_time);

    ///TODO: Record limit exceeded
    const auto write_query_full = std::format(
        "UPDATE LEADERBOARD"
        " SET alias ='{}'"
        ",game_id ='{}'"
        ",game_state ='{}'"
        ",moves ='{}'"
        ",elapsed_time ='{}'"
        ",local_time = datetime('now', 'localtime')"
        " WHERE local_time = ( SELECT MIN(local_time)"
        "FROM LEADERBOARD)"
        , r.alias, r.game_id, r.state, r.moves, r.elapsed_time);

    ///TODO: This query is to prevent duplicate ids in the database
    const auto unique_id_query = std::format(
        "SELECT * "
        "FROM LEADERBOARD "
        "WHERE EXISTS ("
        "SELECT game_id "
        "WHERE game_id = '{}')", r.game_id
    );

    sqlite3_prepare_v2(*dbm.connection(), unique_id_query.c_str(), -1, &converted_query, nothing);
    sqlite3_step(converted_query);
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
#include "../include/directory_manager.hpp"
#include "../include/util.hpp"

auto Util::load_font() -> const sf::Font&
{
    static const auto f = sf::Font{ Directory_Manager::assets_dir()
        / "fonts" / "galafera-med-font" / "GalaferaMediumItalic-JpXJK.ttf" };

    return f;
}

auto Util::date_time() -> std::string
{
    const auto time_now = std::chrono::zoned_time<std::chrono::system_clock::duration
        , const std::chrono::time_zone*>
    {
        std::chrono::current_zone(), // may throw
        std::chrono::system_clock::now()
    };

    return std::format("Date: {:%a:%b:%d:%y %I:%M %p}", time_now.get_local_time());
}

auto Util::allocate(Pile& stack)
-> void
{
    auto& [state, card, rank, pos] = stack;
    std::ranges::fill_n(std::back_inserter(card), BAC::cards_pile, Card{});
}

auto Util::s_to_i(std::string_view target) -> int
{
    auto result = 0;

    std::from_chars(target.data(), target.data()
        + target.size(), result);

    return result;
}
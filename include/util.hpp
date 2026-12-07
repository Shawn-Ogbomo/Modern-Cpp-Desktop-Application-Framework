#ifndef UTIL_HPP
#define UTIL_HPP

#include <chrono>
#include <string>

#include "../include/board.hpp"
#include "../include/card.hpp"
#include "../include/exceptions.hpp"

namespace Util
{
    auto load_font() -> const sf::Font&;
    auto date_time() -> std::string;
    auto allocate(Pile& stack) -> void;
    auto s_to_i(const char* begin, const char* end) -> int;
}

#endif // UTIL_HPP
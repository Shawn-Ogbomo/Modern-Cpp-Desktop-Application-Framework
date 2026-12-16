#ifndef BOARD_HPP
#define BOARD_HPP

#include <array>
#include <deque>
#include <utility>

#include "../include/deck.hpp"

struct Pile
{
    bool active{};
    std::deque<Card> cards;
    Rank_Lib::Rank rank{};
    sf::Vector2f location;
};

namespace Board_Aliases_Constants
{
    constexpr auto cards_pile = 4;
    constexpr auto total_piles = 13;
    using Piles = std::array<Pile, total_piles>;
};

namespace BAC = Board_Aliases_Constants;

class Board : public sf::Drawable
{
public:
    explicit Board(Deck& d);

    Board(Board&&) = delete;
    auto operator = (Board&&)
        -> Board & = delete;

    auto operator()(sf::Vector2f pos = {}) -> void;
    operator bool() const { return static_cast<bool>(mode); }

    auto state() & ->ButtonMode& { return mode; }
    auto active_pile() & -> Rank_Lib::Rank& { return pos_prev; }
    auto active_pile() const& -> int { return static_cast<int>(pos_prev); }

    auto source_pile() -> std::span<Pile>& { return internal_source_pile; }
    auto destination_pile() -> std::span<Pile>& { return internal_destination_pile; }
    auto source_pile() const -> const std::span<const Pile> { return internal_source_pile; }
    auto destination_pile() const -> const std::span<const Pile> { return internal_destination_pile; }

    auto piles() & -> BAC::Piles& { return internal_piles; }
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;
private:
    BAC::Piles internal_piles{};
    ButtonMode mode{};
    Rank_Lib::Rank pos_prev{};
    std::span<Pile> internal_source_pile;
    std::span<Pile> internal_destination_pile;
};

auto move_card(sf::Sprite& img_f, sf::Sprite& img_b
    , sf::Vector2f pos, std::span<Pile>& src, std::span<Pile>& dst,
    bool update_It_state = false)
    -> void;

#endif // BOARD_HPP
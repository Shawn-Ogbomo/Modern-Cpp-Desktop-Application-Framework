#ifndef   STATE_HPP
#define	 STATE_HPP

#include <concepts>
#include <variant>
#include <iostream>
#include <type_traits>
#include <map>

namespace Button_Names
{
    enum class Media
    {
        prev, pause, play, next, stop
    };

    enum class Confirm
    {
        no, yes
    };

    enum class Confirm_Input
    {
        cancel, ok
    };

    enum class Exit
    {
        restart, quit
    };

    enum class General
    {
        up, down, ok
    };

    enum class Game_State
    {
        paused, playing, win, lose
    };

    inline auto buttons(std::string_view sv1, std::string_view sv2)
        -> std::unordered_map<std::string_view, float>
    {
        const auto confirm_button_pos = std::unordered_map<std::string_view, float>
        {
            { sv1,502.0f },{ sv2,417.0f }
        };

        return confirm_button_pos;
    }

    template <typename T>
    concept Is_Confirm_Enum =
        std::same_as<T, Confirm>
        || std::same_as<T, Confirm_Input>;

    template<typename T>
    concept Is_General_Media_Confirm =
        std::same_as<T, Media>
        || std::same_as<T, General>
        || Is_Confirm_Enum<T>;

    template <typename T>
    concept Is_Valid_Enum = Is_General_Media_Confirm<T>
        || std::same_as<T, Game_State>
        || std::same_as<T, Exit>;

    inline auto operator++(Is_General_Media_Confirm auto& m) -> decltype(m)
    {
        using m_non_ref = std::remove_cvref_t<decltype(m)>;

        const auto& last_button = [m] -> int
            {
                std::unordered_map<std::variant<Media, General, Confirm, Confirm_Input>
                    , int> um =
                {
                    { Media::stop, 4 } ,{ Media::next,4 },{ Media::play,4 }
                    ,{ Media::pause,4 },{ Media::prev,4 }
                    ,{ General::ok, 2 },{ General::up, 2 },{ General::down, 2 }
                    ,{ Confirm::no, 1 },{ Confirm::yes,1 }
                    ,{ Confirm_Input::cancel, 1 },{ Confirm_Input::ok, 1 }
                };

                return um.find(m)->second;
            };

        return m = (m == static_cast<m_non_ref> (last_button())
            ? static_cast<m_non_ref>(0)
            : static_cast<m_non_ref>(static_cast<int>(m) + 1));
    }
};

enum class Page
{
    one = 1, two, three
};

inline std::unordered_map<Page, int> pages
{
    { Page::one, 1 },{ Page::two,11 },{ Page::three,21 }
};

enum class ButtonMode
{
    off, on
};

enum class Card_State
{
    face_down, face_up
};

struct State_Label
{
    std::array <std::string, 4> states{
        std::format("State{:>17}{:>7}" , ':' ,"Paused"),
        std::format("State{:>17}{:>8}" , ':' ,"Playing"),
        std::format("State{:>17}{:>4}" , ':' ,"Win"),
        std::format("State{:>17}{:>5}" , ':' ,"Lose")
    };
};

inline auto get_labels() -> const State_Label&
{
    static const auto labels = State_Label{};
    return labels;
}

#endif // STATE_HPP
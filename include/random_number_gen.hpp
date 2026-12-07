#ifndef  RANDOM_NUMBER_GEN_HPP
#define  RANDOM_NUMBER_GEN_HPP

#include <random>
#include <concepts>

class Random_Number_Gen
{
public:
    Random_Number_Gen(int min = 0, int max = 51) : dst{ min,max }
    {
        std::generate(std::begin(seed_data), std::end(seed_data),
            std::ref(rd));

        std::seed_seq seq(std::begin(seed_data), std::end(seed_data));

        g = std::mt19937{ seq };
    }

    auto random_number() -> int { return dst(g); }

    auto generator() -> std::mt19937 { return g; }
private:
    std::random_device rd;
    std::mt19937 g{};
    std::uniform_int_distribution<> dst{};
    std::array<int, std::mt19937::state_size> seed_data{};
};

using rnd = Random_Number_Gen;

/// TODO: Use this in the templated arugment vals
///finish later.
//template <typename T>
//concept is_container_type
//= std::is_copy_constructible_v<T>
//&& std::is_destructible_v<T>;

auto unique_num(int min, int max
    , const auto& vals) -> int
{
    auto gen = rnd{ min,max };

    auto id = gen.random_number();

    const auto& duplicates = [&id](auto v) ->bool
        {
            return static_cast<int>(v) == id;
        };

    while (std::ranges::any_of(vals, duplicates))
    {
        id = gen.random_number();
    }

    return id;
}

#endif // RANDOM_NUMBER_GEN_HPP
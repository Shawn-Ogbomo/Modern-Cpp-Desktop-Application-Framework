#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Transformable.hpp>

#include "../include/time_status.hpp"
#include "../include/text_box.hpp"
#include "../include/util.hpp"

namespace chr = std::chrono;

auto Time_Status::update(const sf::Clock& c) & -> void
{
    const auto elapsed = chr::hh_mm_ss{ c.getElapsedTime().toDuration() };

    elapsed_time.setString(std::format(
        "Elapsed Time: {}:{}:{} "
        , elapsed.hours(), elapsed.minutes(), elapsed.seconds()));

    date.setString(Util::date_time());
}

Time_Status::Time_Status()
{
    elapsed_time.setCharacterSize(26);
    elapsed_time.setPosition({ 0, 871 });
    elapsed_time.setFillColor(TBAC::peach_beige);

    date.setCharacterSize(26);
    date.setPosition({ 600, 871 });
    date.setFillColor(TBAC::peach_beige);
}

void Time_Status::draw(sf::RenderTarget& target
    , sf::RenderStates states) const
{
    target.draw(date);
    target.draw(elapsed_time);
}
#include "../include/directory_manager.hpp"
#include "../include/music_player.hpp"

using namespace std::chrono_literals;
namespace D_M = Directory_Manager;
namespace fs = std::filesystem;
namespace B_N = Button_Names;
namespace rng = std::ranges;
using namespace std::string_literals;

Music_Player::Music_Player(const Button_Manager& bm) :
    songs{ std::make_unique <sf::Music[]>(MPAC::song_limit) }
    , song_names{ std::make_unique<Track_Title[]>(MPAC::song_limit) }
{
    caption.setString("Song: ");
    caption.setCharacterSize(26);
    caption.setPosition({ 600, 842 });
    caption.setFillColor(TBAC::peach_beige);

    auto index = 0;
    const auto& audio_dir = D_M::assets_dir() / "audio/";

    for (const auto& song : fs::directory_iterator{ audio_dir })
    {
        if (index == MPAC::song_limit)
        {
            throw std::out_of_range{ "Song limit exceeded.\n" };
        }

        song_names[index]
            = Track_Title{ song.path().filename().stem().string() };

        songs[index] = sf::Music{ song };

        song_names[index].name.setCharacterSize(26);
        song_names[index].name.setPosition({ 674, 842 });
        song_names[index].name.setFillColor(TBAC::peach_beige);

        ++index;
    }

    if (fs::is_empty(audio_dir) || index < MPAC::song_limit)
    {
        throw std::invalid_argument{ std::format("Song limit unfulfilled: {}"
        ,MPAC::song_limit) };
    }

    auto button_pos = sf::Vector2f{ 452.0f - 35.0f, 842.0f };

    for (auto internal_index = B_N::Media{}; const auto& texture : bm.textures())
    {
        menu_properties.state_buttons[static_cast<int>(internal_index)]
            = { texture, internal_index, button_pos };

        ++internal_index;
        button_pos.x += 35;
    }

    operator()(B_N::Media::play);
}

void Music_Player::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    target.draw(caption);
    target.draw(song_names[current_song].name);
    rng::for_each(menu_properties.state_buttons
        , [&target](const auto& button) {
            target.draw(button);
        });
}

auto Music_Player::idle() & -> void
{
    if (const auto& done = songs[current_song]; done.getPlayingOffset()
        >= done.getDuration() - 500'000us) [[unlikely]]
    {
        operator()(B_N::Media::next);
    }
}

auto Music_Player::operator()(Button_Names::Media name) & ->void
{
    const auto& stop = [&, this] { songs[current_song].stop(); };
    const auto& play = [&, this] { songs[current_song].play(); };
    const auto& pause = [&, this] { songs[current_song].pause(); };

    const auto& next = [&, this] { current_song = (current_song < MPAC::song_limit - 1)
        ? ++current_song : 0; };

    const auto& prev = [&, this] { current_song = (current_song > 0)
        ? --current_song : current_song = MPAC::song_limit - 1; };

    switch (name)
    {
    case B_N::Media::prev:
        stop();
        prev();
        play();
        break;
    case B_N::Media::pause:
        pause();
        break;
    case B_N::Media::play:
        play();
        break;
    case B_N::Media::next:
        stop();
        next();
        play();
        break;
    case B_N::Media::stop:
        stop();
        break;
    }
}
#ifndef PLAYLIST_H
#define PLAYLIST_H

#include "LinkList.h"
#include "Song.h"

#include <cstddef>
#include <ostream>
#include <string>

class Playlist {
public:
    [[nodiscard]] bool addSong(const std::string& name, const std::string& artist) {
        if (name.empty() || artist.empty()) {
            return false;
        }

        const Song candidate(name, artist);
        if (songs_.findIf([&candidate](const Song& song) {
                return song.sameAs(candidate);
            }) != nullptr) {
            return false;
        }

        songs_.pushBack(candidate);
        return true;
    }

    [[nodiscard]] bool deleteSong(const std::string& name) {
        return songs_.eraseIf([&name](const Song& song) {
            return song.name() == name;
        });
    }

    [[nodiscard]] const Song* searchSong(const std::string& name) const {
        return songs_.findIf([&name](const Song& song) {
            return song.name() == name;
        });
    }

    void showAll(std::ostream& output) const {
        std::size_t index = 1;
        songs_.forEach([&output, &index](const Song& song) {
            output << index++ << ". ";
            song.display(output);
            output << '\n';
        });
    }

    [[nodiscard]] bool empty() const noexcept { return songs_.empty(); }
    [[nodiscard]] std::size_t size() const noexcept { return songs_.size(); }

private:
    LinkList<Song> songs_;
};

#endif

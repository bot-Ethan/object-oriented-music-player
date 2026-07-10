#ifndef SONG_H
#define SONG_H

#include <ostream>
#include <string>
#include <utility>

class Song {
public:
    Song(std::string name, std::string artist)
        : name_(std::move(name)), artist_(std::move(artist)) {}

    [[nodiscard]] const std::string& name() const noexcept { return name_; }
    [[nodiscard]] const std::string& artist() const noexcept { return artist_; }

    void display(std::ostream& output) const {
        output << "《" << name_ << "》 - " << artist_;
    }

    [[nodiscard]] bool sameAs(const Song& other) const noexcept {
        return name_ == other.name_ && artist_ == other.artist_;
    }

private:
    std::string name_;
    std::string artist_;
};

#endif

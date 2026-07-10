#include "Playlist.h"

#include <iostream>
#include <sstream>
#include <string>

namespace {
int failures = 0;

void check(bool condition, const char* expression, int line) {
    if (!condition) {
        std::cerr << "Check failed at line " << line << ": " << expression << '\n';
        ++failures;
    }
}
}  // namespace

#define CHECK(expression) check((expression), #expression, __LINE__)

int main() {
    Playlist playlist;
    CHECK(playlist.empty());
    CHECK(!playlist.addSong("", "Artist"));

    CHECK(playlist.addSong("Song A", "Artist 1"));
    CHECK(playlist.addSong("Song B", "Artist 2"));
    CHECK(playlist.addSong("Song C", "Artist 3"));
    CHECK(!playlist.addSong("Song A", "Artist 1"));
    CHECK(playlist.size() == 3);

    const Song* result = playlist.searchSong("Song B");
    CHECK(result != nullptr);
    CHECK(result != nullptr && result->artist() == "Artist 2");
    CHECK(playlist.searchSong("Missing") == nullptr);

    std::ostringstream output;
    playlist.showAll(output);
    const std::string listing = output.str();
    CHECK(listing.find("1. 《Song A》 - Artist 1") != std::string::npos);
    CHECK(listing.find("2. 《Song B》 - Artist 2") != std::string::npos);
    CHECK(listing.find("3. 《Song C》 - Artist 3") != std::string::npos);

    CHECK(playlist.deleteSong("Song B"));
    CHECK(playlist.searchSong("Song B") == nullptr);
    CHECK(playlist.size() == 2);
    CHECK(playlist.deleteSong("Song C"));
    CHECK(playlist.deleteSong("Song A"));
    CHECK(playlist.empty());
    CHECK(!playlist.deleteSong("Missing"));
    CHECK(playlist.addSong("Song D", "Artist 4"));
    CHECK(playlist.size() == 1);
    CHECK(playlist.searchSong("Song D") != nullptr);

    if (failures == 0) {
        std::cout << "All playlist tests passed.\n";
    }
    return failures == 0 ? 0 : 1;
}

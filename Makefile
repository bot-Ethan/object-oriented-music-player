CXX := clang++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic
BUILD_DIR := build

.PHONY: all run test sanitize clean

all: $(BUILD_DIR)/music_player

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/music_player: main.cpp LinkList.h MusicPlayer.h Playlist.h Song.h | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -O2 main.cpp -o $@

$(BUILD_DIR)/playlist_tests: tests.cpp LinkList.h Playlist.h Song.h | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -O2 tests.cpp -o $@

run: $(BUILD_DIR)/music_player
	./$(BUILD_DIR)/music_player

test: $(BUILD_DIR)/playlist_tests
	./$(BUILD_DIR)/playlist_tests

sanitize: clean
	mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer tests.cpp -o $(BUILD_DIR)/playlist_tests
	./$(BUILD_DIR)/playlist_tests

clean:
	rm -rf $(BUILD_DIR)

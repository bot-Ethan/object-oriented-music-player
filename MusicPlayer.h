#ifndef MUSIC_PLAYER_H
#define MUSIC_PLAYER_H

#include "Playlist.h"

#include <iostream>
#include <sstream>
#include <string>

class MusicPlayer {
public:
    void run() {
        std::cout << "=== 音乐播放列表管理器 ===\n";

        while (true) {
            showMenu();

            int choice = 0;
            if (!readChoice(choice)) {
                if (std::cin.eof()) {
                    std::cout << "\n已退出。\n";
                    return;
                }
                std::cout << "请输入 0 到 4 之间的整数。\n\n";
                continue;
            }

            switch (choice) {
                case 1:
                    addSong();
                    break;
                case 2:
                    showPlaylist();
                    break;
                case 3:
                    deleteSong();
                    break;
                case 4:
                    searchSong();
                    break;
                case 0:
                    std::cout << "已退出。\n";
                    return;
                default:
                    std::cout << "请输入 0 到 4 之间的整数。\n";
                    break;
            }
            std::cout << '\n';
        }
    }

private:
    static void showMenu() {
        std::cout << "1. 添加歌曲\n"
                  << "2. 查看播放列表\n"
                  << "3. 删除歌曲\n"
                  << "4. 搜索歌曲\n"
                  << "0. 退出\n"
                  << "请选择：";
    }

    static bool readChoice(int& choice) {
        std::string line;
        if (!std::getline(std::cin, line)) {
            return false;
        }

        std::istringstream input(line);
        if (!(input >> choice)) {
            return false;
        }

        std::string extra;
        return !(input >> extra);
    }

    static bool readRequiredLine(const char* prompt, std::string& value) {
        std::cout << prompt;
        if (!std::getline(std::cin, value)) {
            return false;
        }
        return !value.empty();
    }

    void addSong() {
        std::string name;
        std::string artist;
        if (!readRequiredLine("歌曲名：", name)
            || !readRequiredLine("艺术家：", artist)) {
            std::cout << "歌曲名和艺术家不能为空。\n";
            return;
        }

        if (playlist_.addSong(name, artist)) {
            std::cout << "已添加到播放列表。\n";
        } else {
            std::cout << "添加失败：该歌曲已存在。\n";
        }
    }

    void showPlaylist() const {
        if (playlist_.empty()) {
            std::cout << "播放列表为空。\n";
            return;
        }

        std::cout << "--- 播放列表（" << playlist_.size() << " 首）---\n";
        playlist_.showAll(std::cout);
    }

    void deleteSong() {
        std::string name;
        if (!readRequiredLine("输入要删除的歌曲名：", name)) {
            std::cout << "歌曲名不能为空。\n";
            return;
        }

        std::cout << (playlist_.deleteSong(name) ? "删除成功。\n" : "未找到该歌曲。\n");
    }

    void searchSong() const {
        std::string name;
        if (!readRequiredLine("输入要搜索的歌曲名：", name)) {
            std::cout << "歌曲名不能为空。\n";
            return;
        }

        const Song* song = playlist_.searchSong(name);
        if (song == nullptr) {
            std::cout << "未找到该歌曲。\n";
            return;
        }

        std::cout << "搜索结果：";
        song->display(std::cout);
        std::cout << '\n';
    }

    Playlist playlist_;
};

#endif

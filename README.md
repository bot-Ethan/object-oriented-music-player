# Object-Oriented Music Player

English | [中文](README.zh.md)

A C++17 command-line playlist manager built around `Song`, `Playlist`, `MusicPlayer`, and a generic `LinkList<T>`. It demonstrates object-oriented layering, template programming, and RAII-based resource ownership.

> The current version manages song metadata and playlist operations. It does not decode audio, output sound, or control real media playback.

## Features

- Preserve insertion order when displaying songs
- Reject empty fields and exact duplicate records
- Search for a song by its exact title
- Delete the first song matching a title
- Handle non-numeric choices, out-of-range options, and EOF safely

## Architecture

| Component | Responsibility |
| --- | --- |
| `Song` | Encapsulates song title and artist metadata |
| `LinkList<T>` | Implements generic append, search, erase, and traversal operations |
| `Playlist` | Owns playlist rules such as validation and duplicate detection |
| `MusicPlayer` | Handles command-line interaction and input validation |

Each linked-list node is exclusively owned by `std::unique_ptr`, so cleanup is automatic. A non-owning tail pointer enables O(1) appends while preserving insertion order. Internal nodes remain hidden from the playlist layer.

## Complexity

| Operation | Time |
| --- | --- |
| Append | O(1) |
| Search by title | O(n) |
| Delete by title | O(n) |
| List all songs | O(n) |

## Build on macOS

Requirements: macOS and Apple Clang, which can be installed with `xcode-select --install`.

```bash
make
make run
```

Run the automated tests with:

```bash
make test
make sanitize
```

The sanitizer target enables AddressSanitizer and UndefinedBehaviorSanitizer. A `CMakeLists.txt` is also provided for environments with CMake 3.20 or newer.

In VS Code, press `Cmd+Shift+B` to configure and build. The included tasks can also run the application and tests. Install CodeLLDB to use the included debug configuration.

## Engineering Outcomes

- Make and CMake workflows build both the application and its tests
- Warning-clean compilation with `-Wall -Wextra -Wpedantic`
- Automated coverage of insertion order, duplicate rejection, search, deletion, and empty-list boundaries
- RAII removes manual memory cleanup and decouples the linked-list implementation from playlist rules

## Project Structure

```text
.
├── README.zh.md
├── README.md
├── LICENSE
├── CMakeLists.txt
├── Makefile
├── LinkList.h
├── MusicPlayer.h
├── Playlist.h
├── Song.h
├── main.cpp
├── tests.cpp
└── .vscode/
```

## License

[MIT](LICENSE)

## Roadmap

- Persist playlists to local storage
- Add fuzzy search, multiple playlists, and sorting
- Integrate a macOS audio framework for real media playback

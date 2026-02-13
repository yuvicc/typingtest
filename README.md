# Terminal Typing Speed Test

A MonkeyType-inspired terminal typing speed test built in C++ with ncurses. Practice typing real code snippets in multiple programming languages, track your progress, and customize the experience.

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue) ![ncurses](https://img.shields.io/badge/ncurses-6+-green) ![License](https://img.shields.io/badge/license-MIT-brightgreen)

---

## Features

- 5 supported languages: C++, Rust, Python, JavaScript, Java
- Real-time stats: WPM, Raw WPM, Accuracy, Timer, Progress bar
- Color-coded feedback: green for correct, red with underline for wrong, highlighted cursor
- History saved to `~/.typingtest/history.csv`
- Keyboard navigation with arrow keys or vim-style j/k
- Auto-scrolling for longer snippets with line numbers
- Results overlay with performance rating on completion
- CLI flags: `--help`, `--version`, `--reset`

---

## Prerequisites

**Compiler**: g++ or clang++ with C++17 support
**Library**: ncurses development headers

### Install ncurses

| OS | Command |
|---|---|
| Ubuntu / Debian | `sudo apt-get install libncurses5-dev` |
| Fedora / RHEL | `sudo dnf install ncurses-devel` |
| Arch Linux | `sudo pacman -S ncurses` |
| macOS | Built-in (or `brew install ncurses`) |

---

## Build

### Option 1: CMake (recommended)

```bash
cmake -B build
cmake --build build
```

### For system wide install:

```
sudo cmake --install build
```

The binary will be at `build/typingtest`.

### Option 2: Make

```bash
make
```

The binary will be at `./typingtest`.
---

## Usage

```bash
./typingtest              # Launch the app
./typingtest --help       # Show help
./typingtest --version    # Show version
./typingtest --reset      # Reset all settings and history
```

---

## Controls

### Main Menu
| Key | Action |
|---|---|
| Up/Down or j/k | Navigate |
| Enter | Select |
| 1-3 | Quick select |
| q / Esc | Quit |

### Typing Test
| Key | Action |
|---|---|
| Just type | Start timer and type |
| Backspace | Fix mistakes |
| Tab | Insert spaces (configurable width) |
| Enter | Newline |
| Ctrl+R | Restart with new snippet |
| Esc | Back to menu |

### History
| Key | Action |
|---|---|
| Up/Down or j/k | Scroll |
| PgUp/PgDn | Fast scroll |
| c | Clear all history |
| Esc / q | Back |

### Settings
| Key | Action |
|---|---|
| Up/Down or j/k | Navigate |
| Enter/Space/Right | Cycle option |
| Esc / q | Save and back |

---

## Supported Languages

| Language | Snippet Count | Categories |
|---|---|---|
| C++ | 26 | Basics, OOP, Std Library, Modern, Algorithms |
| Rust | 10 | Basics, OOP (Traits/Structs), Std Library, Modern, Algorithms |
| Python | 10 | Basics, OOP, Std Library, Modern, Algorithms |
| JavaScript | 10 | Basics, OOP (Classes), Std Library, Modern, Algorithms |
| Java | 10 | Basics, OOP, Std Library, Modern, Algorithms |

Select a language in Settings. The chosen language persists across sessions.

---

## Snippet Categories

| Category | Description |
|---|---|
| Basics | Variables, functions, control flow, recursion |
| OOP | Classes, structs, traits, inheritance, polymorphism |
| Std Library | Collections, data structures, standard library usage |
| Modern | Language-specific modern features (smart pointers, async/await, pattern matching, etc.) |
| Algorithms | Binary search, sorting, FizzBuzz, and more |

---

## Difficulty Levels

| Level | Character Count |
|---|---|
| Short | < 200 characters |
| Medium | 200 - 400 characters |
| Long | > 400 characters |
| Any | All snippets |

---

## Color Themes

Choose between Default, Solarized, Monokai, and Dracula in Settings.

---

## Data Storage

All user data is stored in `~/.typingtest/`:

```
~/.typingtest/
├── config.txt       # Settings (key=value format)
└── history.csv      # Test results (CSV format)
```

To reset everything: `./typingtest --reset`

---

## Project Structure

```
typingtest/
├── CMakeLists.txt
├── Makefile
├── README.md
├── include/
│   ├── app.h             # Application controller
│   ├── config.h          # Settings and enums
│   ├── history.h         # Test history persistence
│   ├── snippets.h        # Snippet storage
│   ├── typing_test.h     # Core test engine
│   └── ui.h              # ncurses UI renderer
└── src/
    ├── main.cpp           # Entry point and CLI
    ├── app.cpp            # State machine and input
    ├── config.cpp         # Config persistence
    ├── history.cpp        # CSV history I/O
    ├── snippets.cpp       # Snippet definitions (all languages)
    ├── typing_test.cpp    # Test logic and stats
    └── ui.cpp             # All drawing code
```

---

## Adding Custom Snippets

Edit `src/snippets.cpp` and add entries to the constructor:

```cpp
snippets_.push_back({
R"(fn main() {
    println!("Hello, world!");
})", SnippetCategory::BASICS, "Hello World", Language::RUST});
```

Each snippet needs a code string, category, title, and language. Rebuild after adding snippets.

---

## How WPM is Calculated

- **WPM** = (correct characters / 5) / minutes elapsed
- **Raw WPM** = (all characters typed / 5) / minutes elapsed
- **Accuracy** = correct characters / total characters typed x 100%

---

## License

MIT License. Feel free to modify and distribute.

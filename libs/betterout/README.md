> Menşei: `dethrandir/betterout` (private arşiv) · [collection-of-libraries](https://github.com/dethrandir/collection-of-libraries) içine geçmişiyle taşındı.

# BetterOut

**BetterOut** is a lightweight, header-only C++ logging and output library designed for clean console output and simple log file management.  
It features ANSI color support, output types, theme customization, and a minimal API to keep your code clean and readable.

---

## ✨ Features

- ✅ Header-only, no dependencies
- 🎨 ANSI terminal color support
- 🗃️ Log to file with timestamped filenames
- 🧠 Customizable output types and color themes
- 🧼 Simple and minimalistic API
- 🧩 Logging can be toggled at runtime
- 🚫 Optional color output (for non-ANSI terminals)

---

## 🚀 Getting Started

### Include the header

```cpp
#include "BetterOut.hpp"
```

### Create an instance

```cpp
BetterOut logger(true, "logs");
logger.enableColors();
```

### Logging and Output

```cpp
logger.log(BetterOut::OutputType::Info, "Application started.");

logger.out(false, "This is a regular message.");
logger.out(true, "This is an important message!");
logger.log(BetterOut::OutputType::Error, "An error occurred.");
```

### Custom Color Theme

```cpp
logger.setTheme({
    {"Error", BetterOut::Color::BrightRed},
    {"Warning", BetterOut::Color::BrightYellow},
    {"Info", BetterOut::Color::BrightCyan},
    {"Default", BetterOut::Color::White},
    {"ImportantOutput", BetterOut::Color::BrightMagenta}
});
```

### Optional Controls

```cpp
logger.clearLog();                    // Truncate current log file
logger.disableColors();              // Disable ANSI coloring
logger.setColor(BetterOut::Color::Green); // Set default output color
```

---

## 📁 Output Format

Console output uses ANSI color codes. Log files are saved under the given directory with filenames like:

```
log_20250708_154512.txt
```

Each log line has the following format:

```
(OutputType)(Timestamp) "Message"
```

---

## 📄 License

BetterOut is licensed under the MIT License — feel free to use, modify and share!
> Menşei: `dethrandir/localita` (private arşiv) · [collection-of-libraries](https://github.com/dethrandir/collection-of-libraries) içine geçmişiyle taşındı.

![Language: C++](https://img.shields.io/badge/language-C%2B%2B-00599C?logo=c%2B%2B&logoColor=white)
![License: MIT](https://img.shields.io/badge/license-MIT-green)
![Lightweight](https://img.shields.io/badge/lightweight-%E2%9C%85-blue)



# LOCALITA

> Minimal and lightweight localization system for modern C++ projects.

---

## ✨ Overview

**Localita** is a single-header, dependency-free localization library written in C++. It supports easy text internationalization for applications, games, command-line tools, and more.

* ✅ Lightweight & fast
* ✅ Fallback locale system
* ✅ Supports `.txt` and `.ini` formats
* ✅ Caches locale files for performance
* ✅ Fully modular & easy to integrate
* ✅ Comment and group-aware parsing

---

## 📂 File Format

Supported file types:

* `.txt`
* `.ini`

### Example locale file: `en.ini`

```ini
[General]
TEXT_GREETING = "Hello"
TEXT_GOODBYE = "Goodbye"

[Errors]
TEXT_ERROR = "Something went wrong."

# This is a comment
TEXT_HIDDEN = "Hidden message"
```

* Lines starting with `#` or `[` are ignored.
* Values can be wrapped in double quotes to allow `=` and extra spaces.

---

## 🚀 Getting Started

### 1. Include the header

```cpp
#include "Localita.hpp"
```

### 2. Example usage

```cpp
Localita loc;
loc.setLocalePath("locales");
loc.setFallbackLocale("fallback");
loc.init();
loc.setLocale("en");

if (loc.load()) {
    std::cout << loc.getText("TEXT_GREETING") << "\n";
} else {
    std::cerr << "Failed to load locale.\n";
}
```

---

## 📊 API Summary

### Initialization

```cpp
bool init();             // Load locale list & fallback (if set)
void reset();            // Reset all state
```

### Configuration

```cpp
void setLocalePath(const std::string& path);
void setFallbackLocale(const std::string& locale);
void setLocale(const std::string& locale);
```

### Loading

```cpp
bool load();
bool load(const std::string& locale);
bool reload();
bool reload(const std::string& locale);
bool loadFallback();
```

### Caching

```cpp
bool cacheAll();
void clearCache();
bool loadFromCache();
bool loadFromCache(const std::string& locale);
bool reloadFromCache();
bool reloadFromCache(const std::string& locale);
```

### Querying

```cpp
std::string getText(const std::string& key);
bool hasText(const std::string& key) const;

bool isLoaded() const;
bool isCached(const std::string& locale) const;

std::vector<std::string> getAllKeys() const;
std::unordered_map<std::string, std::string> dumpCurrent() const;
```

### Locale Listing

```cpp
std::vector<std::string> listLocales();
std::string listLocalesString();
```

---

## 🌐 Folder Structure

```
project/
├── main.cpp
├── locales/
│   ├── en.ini
│   ├── tr.txt
│   └── fallback.ini
└── include/
    └── Localita.hpp
```

---

## 🌟 Features in Action

```cpp
loc.getText("TEXT_GREETING");      // Locale string
loc.hasText("TEXT_UNKNOWN");      // false
loc.listLocalesString();           // "en tr fallback"
loc.isCached("en");               // true if preloaded
```

---

## 🚧 Roadmap

*

---

## 📖 License

MIT License. Feel free to use, modify, and share.

---

## 👋 Contribute

Issues, suggestions, and PRs welcome! Let's build a great minimal localization system together.

> Made with ❤️ by Efe

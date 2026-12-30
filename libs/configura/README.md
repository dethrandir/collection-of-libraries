> Menşei: `dethrandir/configura` (private arşiv) · [collection-of-libraries](https://github.com/dethrandir/collection-of-libraries) içine geçmişiyle taşındı.

# Configura

**Configura** is a lightweight, modular C++17 library for reading and writing human-readable configuration files, inspired by INI/TOML formats.

It provides:

* Easy parsing and serialization of nested key-value data.
* Section-based configuration layout.
* Backup and restoration utilities.
* Simple API for both file-based and (planned) string-based config access.

---

## Features

* [x] Read and write configuration files with section support.
* [x] Backup configuration files before writing.
* [x] Simple `std::unordered_map<std::string, std::unordered_map<std::string, std::string>>` API.
* [x] Trim support for key/value cleanup.
* [x] Modular file structure.
* [ ] JSON support *(planned)*
* [ ] TOML support *(planned)*
* [ ] String-based input/output *(planned)*

---

## Getting Started

### Build

```bash
mkdir build && cd build
cmake ..
make
```

### Example

```cpp
#include <Configura.hpp>
#include <iostream>

int main() {
    Configura cfg;
    cfg.setConfigFilePath("settings.ini");

    auto config = cfg.readConfig();
    config["User"]["username"] = "admin";
    config["Display"]["theme"] = "dark";

    cfg.saveBackup();
    cfg.writeConfig(config);

    return 0;
}
```

---

## Project Structure

```
configura/
├── include/              # Public headers
│   ├── Configura.hpp
│   ├── FileUtils.hpp
│   └── StringUtils.hpp
├── src/                  # Source files
│   ├── Configura.cpp
│   ├── FileUtils.cpp
│   └── StringUtils.cpp
├── test/                 # Example/test file
│   └── example.cpp
└── CMakeLists.txt
```

---

## API Overview

```cpp
void setConfigFilePath(const std::string& path);
std::string getConfigFilePath() const;

std::unordered_map<std::string, std::unordered_map<std::string, std::string>> readConfig();
bool writeConfig(const std::unordered_map<std::string, std::unordered_map<std::string, std::string>>& config);
bool saveBackup();
```

---

## License

MIT License

---

## Contributing

Feature requests and pull requests are welcome!

### Suggested Enhancements:

* Add JSON parsing/writing using `nlohmann::json`
* Add TOML support
* Support reading/writing from/to `std::string`
* Optional auto-backup on `writeConfig()`
* Config diffing and merging tools

---

Made with ❤️ by [dethrandir23](https://github.com/dethrandir23)
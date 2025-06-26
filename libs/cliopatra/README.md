![C++](https://img.shields.io/badge/code-C++-blue.svg)
![CMake](https://img.shields.io/badge/build-CMake-darkblue.svg)

# cliopatra

A lightweight and customizable C++ command-line argument parser.
Supports booleans, strings, numbers, and multilingual true/false keywords.
Inspired by Egyptian elegance, built for modern CLI tools.
→ Just call her: Cliopatra 👑

## Features

- **Modern C++17**: Uses `std::variant`, `std::map`, and other modern C++ features.
- **Flexible Option Types**: Supports boolean, string, integer, double, and char arguments.
- **Short & Long Flags**: Use `-v` or `--verbose`, `-n` or `--name`, etc.
- **Flexible Syntax**: Accepts both `--flag value` and `--flag=value` forms.
- **Multilingual Boolean Parsing**: Recognizes true/false in many languages and forms (e.g. `yes`, `no`, `evet`, `hayır`, `1`, `0`, `on`, `off`, ...).
- **Easy Integration**: Just include the header and add your options.

## Quick Example

```cpp
#include "include/Cliopatra.h"
#include <iostream>

int main(int argc, char** argv) {
    Cliopatra cliopatra;
    cliopatra.addOption("v", "verbose", Cliopatra::Option::bool_o);
    cliopatra.addOption("n", "name", Cliopatra::Option::string_o);
    cliopatra.addOption("i", "integer", Cliopatra::Option::int_o);
    cliopatra.addOption("d", "double", Cliopatra::Option::double_o);
    cliopatra.addOption("c", "char", Cliopatra::Option::char_o);

    for (const auto& option : cliopatra.parse(argc, argv)) {
        const auto& key = option.first;
        const auto& value = option.second;
        std::cout << "Option: " << key << " = ";
        std::visit([](const auto& val) { std::cout << val; }, value);
        std::cout << std::endl;
    }
    return 0;
}
```

## Example Usage

```sh
./cliopatra --verbose true --name=Cleopatra -i 42 --double=3.14 -c X
```

**Output:**
```
Option: verbose = 1
Option: name = Cleopatra
Option: integer = 42
Option: double = 3.14
Option: char = X
```

## How to Add Options

- `addOption("v", "verbose", Cliopatra::Option::bool_o);`  
  Adds a boolean flag, accessible as `-v` or `--verbose`.
- `addOption("n", "name", Cliopatra::Option::string_o);`  
  Adds a string option, accessible as `-n` or `--name`.
- Supported types: `bool_o`, `string_o`, `int_o`, `double_o`, `char_o`.

## Building

This project uses CMake:

```sh
mkdir build
cd build
cmake ..
make
```

- The main library is built as `cliopatra`.
- Example usage is built as `basic_example`.

## License

This project is licensed under the GNU General Public License v3.0 (GPL-3.0).  
See the [LICENSE](LICENSE) file for details.

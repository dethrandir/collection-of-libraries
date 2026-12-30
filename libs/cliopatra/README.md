> Menşei: `dethrandir/cliopatra` (private arşiv) · [collection-of-libraries](https://github.com/dethrandir/collection-of-libraries) içine geçmişiyle taşındı.

![C++](https://img.shields.io/badge/code-C++-blue.svg)
![Header-Only](https://img.shields.io/badge/build-Header--Only-green.svg)
![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)

# cliopatra
A lightweight and customizable C++ command-line argument parser.
Supports booleans, strings, numbers, and multilingual true/false keywords.
Inspired by Egyptian elegance, built for modern CLI tools.
→ Just call her: CLIopatra 👑

## Features
- **Header-Only**: No compilation or linking required - just include and use!
- **Modern C++17**: Uses `std::variant`, `std::map`, and other modern C++ features.
- **Flexible Option Types**: Supports boolean, string, integer, double, char, and multi-value arguments (multi-string, multi-bool, multi-int, multi-double, multi-char).
- **Short & Long Flags**: Use `-v` or `--verbose`, `-n` or `--name`, etc.
- **Flexible Syntax**: Accepts both `--flag value` and `--flag=value` forms.
- **Multilingual Boolean Parsing**: Recognizes true/false in many languages and forms (e.g. `yes`, `no`, `evet`, `hayır`, `1`, `0`, `on`, `off`, ...).
- **Easy Integration**: Just include the header and add your options.

## Quick Example
```cpp
#include "cliopatra/Cliopatra.hpp"
#include <iostream>

int main(int argc, char** argv) {
    Cliopatra cliopatra;
    cliopatra.addOption("v", "verbose", Cliopatra::Option::bool_o);
    cliopatra.addOption("n", "name", Cliopatra::Option::string_o);
    cliopatra.addOption("i", "integer", Cliopatra::Option::int_o);
    cliopatra.addOption("d", "double", Cliopatra::Option::double_o);
    cliopatra.addOption("c", "char", Cliopatra::Option::char_o);
    cliopatra.addOption("ms", "multi_string", Cliopatra::Option::multi_string_o);
    cliopatra.addOption("mb", "multi_bool", Cliopatra::Option::multi_bool_o);
    cliopatra.addOption("mi", "multi_int", Cliopatra::Option::multi_int_o);
    cliopatra.addOption("md", "multi_double", Cliopatra::Option::multi_double_o);
    cliopatra.addOption("mc", "multi_char", Cliopatra::Option::multi_char_o);

    for (const auto& option : cliopatra.parse(argc, argv)) {
        const auto& key = option.first;
        const auto& value = option.second;
        std::cout << "Option: " << key << " = ";
        std::visit([](const auto& val) {
            using T = std::decay_t<decltype(val)>;
            if constexpr (std::is_same_v<T, std::vector<std::string>> || std::is_same_v<T, std::vector<int>> || std::is_same_v<T, std::vector<double>> || std::is_same_v<T, std::vector<char>>) {
                std::cout << "[";
                for (size_t i = 0; i < val.size(); ++i) {
                    if constexpr (std::is_same_v<T, std::vector<char>>)
                        std::cout << "'" << val[i] << "'";
                    else
                        std::cout << val[i];
                    if (i + 1 < val.size()) std::cout << ", ";
                }
                std::cout << "]";
            } else if constexpr (std::is_same_v<T, std::vector<bool>>) {
                std::cout << "[";
                for (size_t i = 0; i < val.size(); ++i) {
                    std::cout << (val[i] ? "true" : "false");
                    if (i + 1 < val.size()) std::cout << ", ";
                }
                std::cout << "]";
            } else {
                std::cout << val;
            }
        }, value);
        std::cout << std::endl;
    }
    return 0;
}
```

## Example Usage
```sh
./cliopatra --verbose true --name=Cleopatra -i 42 --double=3.14 -c X --multi_string foo bar baz --multi_bool 1 0 true --multi_int 1 2 3 --multi_double 1.1 2.2 3.3 --multi_char a b c
```

**Output:**
```
Option: verbose = 1
Option: name = Cleopatra
Option: integer = 42
Option: double = 3.14
Option: char = X
Option: multi_string = [foo, bar, baz]
Option: multi_bool = [true, false, true]
Option: multi_int = [1, 2, 3]
Option: multi_double = [1.1, 2.2, 3.3]
Option: multi_char = ['a', 'b', 'c']
```

## How to Add Options
- `addOption("v", "verbose", Cliopatra::Option::bool_o);`  
  Adds a boolean flag, accessible as `-v` or `--verbose`.
- `addOption("n", "name", Cliopatra::Option::string_o);`  
  Adds a string option, accessible as `-n` or `--name`.
- Multi-value types: `multi_string_o`, `multi_bool_o`, `multi_int_o`, `multi_double_o`, `multi_char_o`.
- Supported types: `bool_o`, `string_o`, `int_o`, `double_o`, `char_o`, `multi_string_o`, `multi_bool_o`, `multi_int_o`, `multi_double_o`, `multi_char_o`.

## Building
Cliopatra is a **header-only library** - no compilation required! Simply include `Cliopatra.h` in your project.

### Quick Integration
```cpp
#include "cliopatra/Cliopatra.hpp"  // Just add this line!
```

### Compiling the Example
```sh
g++ -std=c++17 -I include -o basic_example examples/basic_example.cpp
./basic_example --verbose true --name="Cleopatra"
```

### With CMake (Optional)
If you prefer CMake for your project:
```cmake
add_executable(my_app main.cpp)
target_include_directories(my_app PRIVATE path/to/cliopatra/include)
```

## License
This project is licensed under the MIT License.  
See the [LICENSE](LICENSE) file for details.

> **Note**: For proprietary projects, consider contacting the author for alternative licensing.

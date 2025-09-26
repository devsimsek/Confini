# Confini

A simple and efficient configuration file parser for C++ that reads INI-style configuration files. It allows for easy retrieval of configuration values organized by sections.

## Table of Contents

- [Features](#features)
- [Installation](#installation)
- [Usage](#usage)
- [Documentation](#documentation)
- [Contributing](#contributing)
- [License](#license)

## Features

- Read INI-style configuration files.
- Supports sections and key-value pairs.
- Trims whitespace from keys and values.
- Throws exceptions for missing sections or keys.

## Installation

To install the **Confini** library using Conan, you can add it to your `conanfile.txt` or `conanfile.py`:

### Using conanfile.txt

```plaintext
[requires]
Confini/1.0

[generators]
cmake
```

Then, run the following command to install the dependencies:

```bash
conan install . --build=missing
```

### Using conanfile.py

You can also create a `conanfile.py`:

```python
from conan import ConanFile
from conan.tools.cmake import CMake, CMakeToolchain, cmake_layout

class ConfiniConan(ConanFile):
    name = "Confini"
    version = "1.0"
    settings = "os", "compiler", "build_type", "arch"
    options = {"shared": [True, False], "fPIC": [True, False]}
    default_options = {"shared": False, "fPIC": True}
    exports_sources = "CMakeLists.txt", "src/*", "include/*"

    def config_options(self):
        if self.settings.os == "Windows":
            del self.options.fPIC

    def layout(self):
        cmake_layout(self)

    def generate(self):
        tc = CMakeToolchain(self)
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        cmake = CMake(self)
        cmake.install()

    def package_info(self):
        self.cpp_info.libs = ["Confini"]
```

Then, run the following command to install the dependencies:

```bash
conan create . user/channel
```

## Usage

Here’s a simple example of how to use the **Confini** library:

```cpp
#include "confini/Confini.h"
#include <iostream>

int main() {
    try {
        Confini::Confini config("config.ini"); // Load the configuration file
        std::string value = config.GetValue("SectionName", "KeyName"); // Retrieve a value
        std::cout << "Value: " << value << std::endl;
    } catch (const std::runtime_error &e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}
```

### Example Configuration File (config.ini)

```
[SectionName]
KeyName = Value
```

### Example Output

When you run the above code with the provided configuration file, you should see output similar to the following in the console:

```
Value: Value
```

## Documentation

The **Confini** library provides a straightforward interface for parsing INI files. Below are the key components and their functionalities:

### Class: Confini

- **Confini(const std::string &file_path)**: Constructor that loads the configuration file from the specified path.
- **GetValue(const std::string &section, const std::string &key) const**: Retrieves the value associated with the specified section and key. Throws an exception if the section or key is not found.

### Private Method

- **Trim(const std::string &str) const**: Trims whitespace from the beginning and end of a string.

You can always see app folder for a simple usecase/example.

## Contributing

Contributions are welcome! Please follow these steps to contribute:

1. Fork the repository.
2. Create a new branch (`git checkout -b feature/YourFeature`).
3. Make your changes and commit them (`git commit -m 'Add some feature'`).
4. Push to the branch (`git push origin feature/YourFeature`).
5. Open a pull request.

## License

This project is licensed under the **MIT License**. See the [LICENSE](LICENSE) file for details.

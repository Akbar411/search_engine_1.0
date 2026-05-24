## Core Features
- **Multi-threaded Indexing**: Document parsing and word frequency calculations are performed concurrently using separate threads (`std::thread`), maximizing processing speed for large text volumes.
- **Thread Safety**: Access to the shared inverted index structure is fully synchronized using `std::mutex` and `std::lock_guard` to prevent race conditions.
- **Configuration Parsing**: Automatic validation of input parameters, engine version tracking, and strict error handling for missing or malformed configuration files.
- **Relevance Ranking**: Search results are sorted using an absolute relevance algorithm normalized into a relative score ranging from 0.0 to 1.0.
- **Automated Testing**: Essential business logic and edge cases are verified through unit tests integrated via the Google Test (GTest) framework.

## Project Structure
```text
search_engine_1.0/
├── .vscode/               # Configuration files for VS Code build and launch pipelines
├── include/               # Header files (*.h)
│   └── nlohmann/          # Third-party JSON library dependency
│       └── json.hpp
├── src/                   # Source files (*.cpp)
├── main.cpp               # System entry point (Executes tests then runs search logic)
├── CMakeLists.txt         # Root CMake configuration script
├── config.json            # Application configuration and text file paths
├── requests.json          # Target search queries
└── README.md              # Technical documentation

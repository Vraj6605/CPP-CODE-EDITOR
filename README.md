# 🚀 Collaborative Code Editor

A real-time collaborative code editor built with modern C++20, featuring syntax highlighting, WebSocket-based collaboration, and a terminal-based interface.

## ✨ Features

- **Real-time Collaboration**: Multiple users can edit the same file simultaneously using WebSocket connections
- **Syntax Highlighting**: Full C++ syntax highlighting with support for keywords, strings, comments, numbers, and operators
- **Terminal Interface**: Lightweight ncurses-based UI that runs in any terminal
- **File Operations**: Create, open, save files with keyboard shortcuts
- **Line Numbers**: Visual line numbering for easy navigation
- **Status Bar**: Real-time cursor position and file information
- **Cross-platform**: Works on Linux, macOS, and Windows

## 🛠️ Requirements

### Linux/macOS
```bash
# Ubuntu/Debian
sudo apt-get install build-essential cmake libncursesw5-dev libnlohmann-json-dev

# macOS
brew install cmake ncurses nlohmann-json
```

### Windows
```bash
# Using vcpkg
vcpkg install pdcurses nlohmann-json
```

## 🏗️ Building

```bash
# Clone the repository
git clone <repository-url>
cd CollaborativeCodeEditor

# Create build directory
mkdir build && cd build

# Configure with CMake
cmake ..

# Build
cmake --build .

# Run
./CollaborativeCodeEditor
```

## 🎮 Controls

| Key | Action |
|-----|--------|
| **Arrow Keys** | Move cursor |
| **Page Up/Down** | Scroll document |
| **Home/End** | Jump to line start/end |
| **Backspace** | Delete character before cursor |
| **Delete** | Delete character at cursor |
| **Enter** | Insert new line |
| **Ctrl+S** | Save file |
| **Ctrl+Q** | Quit editor |
| **Ctrl+O** | Open file (coming soon) |
| **F1** | Show help |

## 🌐 Collaboration

The editor starts a WebSocket server on port 8080 by default. Multiple clients can connect to collaborate on the same file in real-time.

### WebSocket API

#### Connect
```
ws://localhost:8080
```

#### Message Format
```json
{
  "type": "edit",
  "operation": {
    "type": "insert|delete|replace",
    "line": 10,
    "column": 5,
    "content": "text to insert",
    "clientId": 1
  }
}
```

#### File Sync
```json
{
  "type": "file_content",
  "content": "entire file content"
}
```

## 📁 Project Structure

```
CollaborativeCodeEditor/
├── main.cpp                 # Entry point
├── CMakeLists.txt          # Build configuration
├── README.md               # This file
├── editor/                 # Text editor components
│   ├── TextEditor.h
│   └── TextEditor.cpp
├── syntax/                 # Syntax highlighting
│   ├── SyntaxHighlighter.h
│   └── SyntaxHighlighter.cpp
└── network/                # WebSocket server
    ├── WebSocketServer.h
    └── WebSocketServer.cpp
```

## 🔧 Architecture

### Core Components

1. **TextEditor**: Main editor class handling user input, rendering, and file operations
2. **SyntaxHighlighter**: Tokenizes and highlights C++ code with color coding
3. **WebSocketServer**: Manages real-time collaboration between multiple clients

### Design Patterns

- **Observer Pattern**: For real-time collaboration updates
- **Strategy Pattern**: For different language syntax highlighting
- **Factory Pattern**: For creating different token types

## 🎨 Syntax Highlighting

The editor supports comprehensive C++ syntax highlighting:

- **Keywords** (Blue): `int`, `class`, `if`, `for`, etc.
- **Strings** (Green): `"Hello, World!"`, `'c'`
- **Comments** (Cyan): `// Single line`, `/* Multi-line */`
- **Numbers** (Yellow): `42`, `3.14`, `0xFF`, `0b1010`
- **Operators** (Magenta): `+`, `-`, `*`, `==`, `&&`, etc.
- **Functions** (Magenta): Function calls and definitions

## 🚀 Future Enhancements

- [ ] Multi-language support (Python, JavaScript, etc.)
- [ ] Plugin system for extensions
- [ ] Git integration
- [ ] Auto-completion
- [ ] Error checking and linting
- [ ] Theme support
- [ ] Split screen editing
- [ ] Search and replace
- [ ] Macro recording

## 🐛 Known Issues

- WebSocket implementation is simplified and needs proper frame handling
- File dialog not yet implemented (uses default filename)
- No undo/redo functionality yet
- Limited to C++ syntax highlighting

## 🤝 Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 🙏 Acknowledgments

- ncurses library for terminal UI
- nlohmann/json for JSON parsing
- CMake for cross-platform building

---

**Built with ❤️ using modern C++20**

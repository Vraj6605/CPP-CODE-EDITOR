#include "TextEditor.h"
#include "SyntaxHighlighter.h"
#include <fstream>
#include <algorithm>
#include <cctype>

TextEditor::TextEditor(std::unique_ptr<SyntaxHighlighter> highlighter)
    : syntaxHighlighter(std::move(highlighter))
    , cursorX(0), cursorY(0)
    , scrollX(0), scrollY(0)
    , screenWidth(80), screenHeight(24)
    , running(true) {
    
    lines.emplace_back(""); // Start with one empty line
    initCurses();
    updateWindowSize();
}

TextEditor::~TextEditor() {
    cleanupCurses();
}

void TextEditor::initCurses() {
    initscr();
    raw();
    keypad(stdscr, TRUE);
    noecho();
    start_color();
    curs_set(0); // Hide cursor
    
    // Initialize color pairs
    init_pair(1, COLOR_WHITE, COLOR_BLACK);   // Default
    init_pair(2, COLOR_BLUE, COLOR_BLACK);    // Keywords
    init_pair(3, COLOR_GREEN, COLOR_BLACK);   // Strings
    init_pair(4, COLOR_CYAN, COLOR_BLACK);     // Comments
    init_pair(5, COLOR_YELLOW, COLOR_BLACK);   // Numbers
    init_pair(6, COLOR_MAGENTA, COLOR_BLACK);  // Operators
    init_pair(7, COLOR_BLACK, COLOR_WHITE);    // Status bar
    init_pair(8, COLOR_BLACK, COLOR_BLUE);     // Line numbers
}

void TextEditor::cleanupCurses() {
    endwin();
}

void TextEditor::run() {
    while (running) {
        render();
        handleInput();
    }
}

void TextEditor::render() {
    clear();
    
    // Render line numbers
    renderLineNumbers();
    
    // Render text content with syntax highlighting
    int visibleLines = screenHeight - 2; // Leave space for status and help lines
    for (int i = 0; i < visibleLines && (scrollY + i) < lines.size(); ++i) {
        const auto& line = lines[scrollY + i];
        
        // Apply syntax highlighting
        auto highlightedTokens = syntaxHighlighter->highlightLine(line);
        
        int x = 5; // Start after line numbers
        for (const auto& token : highlightedTokens) {
            attron(COLOR_PAIR(token.colorPair));
            for (char c : token.text) {
                if (x - scrollX < screenWidth && x - scrollX >= 0) {
                    mvaddch(i, x - scrollX, c);
                }
                x++;
            }
            attroff(COLOR_PAIR(token.colorPair));
        }
    }
    
    // Render cursor
    if (cursorY - scrollY < visibleLines) {
        attron(COLOR_PAIR(1) | A_REVERSE);
        mvaddch(cursorY - scrollY, (cursorX + 5) - scrollX, ' ');
        attroff(COLOR_PAIR(1) | A_REVERSE);
    }
    
    // Render status line
    renderStatusLine();
    
    // Render help line
    attron(COLOR_PAIR(7));
    mvprintw(screenHeight - 1, 0, "Ctrl+S: Save | Ctrl+Q: Quit | Ctrl+O: Open | F1: Help");
    attroff(COLOR_PAIR(7));
    
    refresh();
}

void TextEditor::renderLineNumbers() {
    attron(COLOR_PAIR(8));
    int visibleLines = screenHeight - 2;
    for (int i = 0; i < visibleLines && (scrollY + i) < lines.size(); ++i) {
        std::string lineNum = std::to_string(scrollY + i + 1);
        while (lineNum.length() < 4) lineNum = " " + lineNum;
        mvprintw(i, 0, "%s ", lineNum.c_str());
    }
    attroff(COLOR_PAIR(8));
}

void TextEditor::renderStatusLine() {
    attron(COLOR_PAIR(7));
    std::string status = currentFile.empty() ? "[Untitled]" : currentFile;
    status += " | Line: " + std::to_string(cursorY + 1) + ", Col: " + std::to_string(cursorX + 1);
    status += " | " + std::to_string(lines.size()) + " lines";
    
    // Fill with spaces to clear the line
    while (status.length() < static_cast<size_t>(screenWidth)) {
        status += " ";
    }
    
    mvprintw(screenHeight - 2, 0, "%s", status.c_str());
    attroff(COLOR_PAIR(7));
}

void TextEditor::handleInput() {
    int ch = getch();
    
    switch (ch) {
        case KEY_UP:
            moveCursor(0, -1);
            break;
        case KEY_DOWN:
            moveCursor(0, 1);
            break;
        case KEY_LEFT:
            moveCursor(-1, 0);
            break;
        case KEY_RIGHT:
            moveCursor(1, 0);
            break;
        case KEY_PPAGE: // Page Up
            scrollY = std::max(0, scrollY - screenHeight + 3);
            cursorY = std::min(cursorY, static_cast<int>(lines.size()) - 1);
            break;
        case KEY_NPAGE: // Page Down
            scrollY = std::min(static_cast<int>(lines.size()) - screenHeight + 2, scrollY + screenHeight - 3);
            cursorY = std::min(cursorY + screenHeight - 3, static_cast<int>(lines.size()) - 1);
            break;
        case KEY_HOME:
            cursorX = 0;
            scrollX = 0;
            break;
        case KEY_END:
            cursorX = lines[cursorY].length();
            if (cursorX > screenWidth - 6) {
                scrollX = cursorX - screenWidth + 6;
            }
            break;
        case KEY_BACKSPACE:
        case 127:
            if (cursorX > 0) {
                cursorX--;
                lines[cursorY].erase(cursorX, 1);
            } else if (cursorY > 0) {
                cursorX = lines[cursorY - 1].length();
                lines[cursorY - 1] += lines[cursorY];
                lines.erase(lines.begin() + cursorY);
                cursorY--;
            }
            break;
        case KEY_DC: // Delete key
            deleteChar();
            break;
        case '\n':
        case KEY_ENTER:
            newLine();
            break;
        case 19: // Ctrl+S
            saveFile();
            break;
        case 17: // Ctrl+Q
            running = false;
            break;
        case 15: // Ctrl+O
            // For simplicity, just show a message
            mvprintw(screenHeight / 2, screenWidth / 2 - 10, "Open feature coming soon!");
            getch();
            break;
        default:
            if (ch >= 32 && ch <= 126) { // Printable characters
                insertChar(static_cast<char>(ch));
            }
            break;
    }
}

void TextEditor::moveCursor(int dx, int dy) {
    int newY = cursorY + dy;
    int newX = cursorX + dx;
    
    // Vertical movement
    if (newY >= 0 && newY < lines.size()) {
        cursorY = newY;
        // Adjust cursorX if line is shorter
        if (cursorX > lines[cursorY].length()) {
            cursorX = lines[cursorY].length();
        }
    }
    
    // Horizontal movement
    if (newX >= 0 && newX <= lines[cursorY].length()) {
        cursorX = newX;
    }
    
    // Update scroll if needed
    if (cursorY - scrollY >= screenHeight - 2) {
        scrollY = cursorY - screenHeight + 3;
    } else if (cursorY < scrollY) {
        scrollY = cursorY;
    }
    
    if (cursorX - scrollX >= screenWidth - 6) {
        scrollX = cursorX - screenWidth + 6;
    } else if (cursorX < scrollX) {
        scrollX = cursorX;
    }
}

void TextEditor::insertChar(char c) {
    lines[cursorY].insert(cursorX, 1, c);
    cursorX++;
    
    // Auto-scroll horizontally
    if (cursorX - scrollX >= screenWidth - 6) {
        scrollX = cursorX - screenWidth + 6;
    }
}

void TextEditor::deleteChar() {
    if (cursorX < lines[cursorY].length()) {
        lines[cursorY].erase(cursorX, 1);
    } else if (cursorY < lines.size() - 1) {
        lines[cursorY] += lines[cursorY + 1];
        lines.erase(lines.begin() + cursorY + 1);
    }
}

void TextEditor::newLine() {
    std::string currentLine = lines[cursorY];
    std::string newLineContent = currentLine.substr(cursorX);
    lines[cursorY] = currentLine.substr(0, cursorX);
    lines.insert(lines.begin() + cursorY + 1, newLineContent);
    
    cursorY++;
    cursorX = 0;
    
    // Auto-scroll vertically
    if (cursorY - scrollY >= screenHeight - 2) {
        scrollY = cursorY - screenHeight + 3;
    }
}

void TextEditor::saveFile() {
    if (currentFile.empty()) {
        currentFile = "untitled.cpp";
    }
    
    std::ofstream file(currentFile);
    if (file.is_open()) {
        for (const auto& line : lines) {
            file << line << "\n";
        }
        file.close();
        
        // Show save message
        mvprintw(screenHeight / 2, screenWidth / 2 - 10, "File saved: %s", currentFile.c_str());
        getch();
    }
}

void TextEditor::updateWindowSize() {
    getmaxyx(stdscr, screenHeight, screenWidth);
}

void TextEditor::setFile(const std::string& filename) {
    currentFile = filename;
    openFile(filename);
}

void TextEditor::openFile(const std::string& filename) {
    std::ifstream file(filename);
    if (file.is_open()) {
        lines.clear();
        std::string line;
        while (std::getline(file, line)) {
            lines.push_back(line);
        }
        if (lines.empty()) {
            lines.emplace_back("");
        }
        file.close();
    }
}

std::string TextEditor::getFileContent() const {
    std::string content;
    for (const auto& line : lines) {
        content += line + "\n";
    }
    return content;
}

void TextEditor::applyRemoteEdit(const std::string& operation) {
    // This would handle real-time collaboration edits
    // For now, it's a placeholder
    // TODO: Implement operational transformation
}

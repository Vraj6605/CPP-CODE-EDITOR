#ifndef TEXT_EDITOR_H
#define TEXT_EDITOR_H

#include <string>
#include <vector>
#include <memory>
#include <ncurses.h>

class SyntaxHighlighter;

class TextEditor {
private:
    std::unique_ptr<SyntaxHighlighter> syntaxHighlighter;
    std::vector<std::string> lines;
    int cursorX, cursorY;
    int scrollX, scrollY;
    int screenWidth, screenHeight;
    std::string currentFile;
    bool running;
    
    void initCurses();
    void cleanupCurses();
    void handleInput();
    void render();
    void renderStatusLine();
    void renderLineNumbers();
    void moveCursor(int dx, int dy);
    void insertChar(char c);
    void deleteChar();
    void newLine();
    void saveFile();
    void openFile(const std::string& filename);
    void updateWindowSize();
    
public:
    explicit TextEditor(std::unique_ptr<SyntaxHighlighter> highlighter);
    ~TextEditor();
    
    void run();
    void setFile(const std::string& filename);
    std::string getFileContent() const;
    void applyRemoteEdit(const std::string& operation);
};

#endif // TEXT_EDITOR_H

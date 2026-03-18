#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include "editor/TextEditor.h"
#include "network/WebSocketServer.h"
#include "syntax/SyntaxHighlighter.h"

int main(int argc, char* argv[]) {
    std::cout << "🚀 Starting Collaborative Code Editor v1.0\n";
    std::cout << "==========================================\n\n";

    try {
        // Initialize syntax highlighter
        auto syntaxHighlighter = std::make_unique<SyntaxHighlighter>();
        
        // Initialize text editor
        auto editor = std::make_unique<TextEditor>(std::move(syntaxHighlighter));
        
        // Initialize WebSocket server for collaboration
        auto server = std::make_unique<WebSocketServer>(8080);
        
        // Start server in background thread
        std::thread serverThread([&server]() {
            server->start();
        });
        
        std::cout << "✅ WebSocket server started on port 8080\n";
        std::cout << "📝 Text editor initialized\n";
        std::cout << "🎨 Syntax highlighting enabled\n\n";
        
        // Start the editor main loop
        editor->run();
        
        // Cleanup
        server->stop();
        serverThread.join();
        
    } catch (const std::exception& e) {
        std::cerr << "❌ Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}

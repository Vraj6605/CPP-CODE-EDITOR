#ifndef WEBSOCKET_SERVER_H
#define WEBSOCKET_SERVER_H

#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <thread>
#include <atomic>

struct ClientConnection {
    int id;
    std::string address;
    bool connected;
};

struct EditOperation {
    enum Type {
        INSERT,
        DELETE,
        REPLACE
    } type;
    int line;
    int column;
    std::string content;
    int clientId;
};

class WebSocketServer {
private:
    int port;
    std::atomic<bool> running;
    std::vector<ClientConnection> clients;
    std::unique_ptr<std::thread> serverThread;
    int nextClientId;
    
    void serverLoop();
    void handleClient(int clientSocket);
    void broadcastEdit(const EditOperation& operation, int excludeClientId = -1);
    void processMessage(const std::string& message, int clientId);
    std::string createEditMessage(const EditOperation& operation);
    EditOperation parseEditMessage(const std::string& message);
    
public:
    explicit WebSocketServer(int port = 8080);
    ~WebSocketServer();
    
    void start();
    void stop();
    void broadcastFileContent(const std::string& content);
    void sendEditOperation(const EditOperation& operation);
    
    std::function<void(const EditOperation&)> onEditReceived;
    std::function<void(int)> onClientConnected;
    std::function<void(int)> onClientDisconnected;
};

#endif // WEBSOCKET_SERVER_H

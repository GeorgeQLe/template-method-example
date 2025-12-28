/**
 * Template Method Pattern - Example 5: Network Protocol Handler
 * Implementation file
 */

#include "network_protocol.hpp"
#include "compat.hpp"
#include <iostream>

namespace NetworkProtocol {

// =============================================================================
// ProtocolHandler Base Class Implementation
// =============================================================================

ProtocolHandler::ProtocolHandler(std::string protocolName)
    : protocolName_(std::move(protocolName)) {}

Response ProtocolHandler::handleRequest(const std::string& rawInput) {
    std::cout << compat::format("\n[{}] Handling request...\n", protocolName_);

    // Step 1: Log the incoming request (hook)
    logRequest(rawInput);

    // Step 2: Parse raw input into structured request (abstract)
    auto request = parseRequest(rawInput);

    // Step 3: Authenticate the request (hook - optional)
    if (!authenticate(request)) {
        return createErrorResponse(401, "Unauthorized");
    }

    // Step 4: Validate the request (abstract)
    if (!validateRequest(request)) {
        return createErrorResponse(400, "Bad Request");
    }

    // Step 5: Apply rate limiting (hook)
    if (!checkRateLimit(request)) {
        return createErrorResponse(429, "Too Many Requests");
    }

    // Step 6: Process the request (abstract)
    auto response = processRequest(request);

    // Step 7: Format the response (abstract)
    auto formattedResponse = formatResponse(response);

    // Step 8: Log the response (hook)
    logResponse(formattedResponse);

    std::cout << compat::format("[{}] Request complete. Status: {}\n",
                              protocolName_, formattedResponse.statusCode);

    return formattedResponse;
}

void ProtocolHandler::logRequest(const std::string& rawInput) {
    std::cout << compat::format("  [LOG] Request received ({} bytes)\n", rawInput.size());
}

void ProtocolHandler::logResponse(const Response& response) {
    std::cout << compat::format("  [LOG] Response sent ({} bytes)\n", response.body.size());
}

bool ProtocolHandler::authenticate(const Request&) {
    return true;  // Default: no authentication
}

bool ProtocolHandler::checkRateLimit(const Request&) {
    return true;  // Default: no rate limiting
}

Response ProtocolHandler::createErrorResponse(int code, const std::string& message) {
    std::cout << compat::format("  [ERROR] {} - {}\n", code, message);
    return Response{code, message, "text/plain"};
}

// =============================================================================
// HttpHandler Implementation
// =============================================================================

HttpHandler::HttpHandler() : ProtocolHandler("HTTP/1.1") {}

Request HttpHandler::parseRequest(const std::string& /*rawInput*/) {
    std::cout << "  [HTTP] Parsing HTTP request line and headers...\n";
    // Simplified parsing
    return Request{"GET", "/api/users", "", {{"Content-Type", "application/json"}}};
}

bool HttpHandler::validateRequest(const Request& request) {
    std::cout << compat::format("  [HTTP] Validating {} {}\n", request.method, request.path);
    // Check for valid HTTP method
    return request.method == "GET" || request.method == "POST"
        || request.method == "PUT" || request.method == "DELETE";
}

Response HttpHandler::processRequest(const Request& request) {
    std::cout << compat::format("  [HTTP] Processing {} request to {}\n",
                              request.method, request.path);
    return Response{200, R"({"users": []})", "application/json"};
}

Response HttpHandler::formatResponse(const Response& response) {
    std::cout << "  [HTTP] Formatting HTTP response with headers...\n";
    return response;  // Add HTTP headers in real implementation
}

bool HttpHandler::authenticate(const Request& /*request*/) {
    std::cout << "  [HTTP] Checking Authorization header...\n";
    // In real code, validate JWT or session
    return true;
}

// =============================================================================
// WebSocketHandler Implementation
// =============================================================================

WebSocketHandler::WebSocketHandler() : ProtocolHandler("WebSocket") {}

Request WebSocketHandler::parseRequest(const std::string& rawInput) {
    std::cout << "  [WS] Parsing WebSocket frame...\n";
    std::cout << "  [WS] Decoding payload from binary frame\n";
    return Request{"MESSAGE", "/chat", rawInput, {}};
}

bool WebSocketHandler::validateRequest(const Request& request) {
    std::cout << "  [WS] Validating WebSocket frame format...\n";
    // Check frame validity
    return !request.body.empty();
}

Response WebSocketHandler::processRequest(const Request& request) {
    std::cout << "  [WS] Processing WebSocket message...\n";
    // Echo server example
    return Response{200, "Echo: " + request.body, "text/plain"};
}

Response WebSocketHandler::formatResponse(const Response& response) {
    std::cout << "  [WS] Encoding response as WebSocket frame...\n";
    return response;
}

void WebSocketHandler::logRequest(const std::string& rawInput) {
    std::cout << compat::format("  [WS] Frame received: \"{}\"\n", rawInput);
}

// =============================================================================
// GrpcHandler Implementation
// =============================================================================

GrpcHandler::GrpcHandler() : ProtocolHandler("gRPC") {}

Request GrpcHandler::parseRequest(const std::string& rawInput) {
    std::cout << "  [gRPC] Deserializing Protocol Buffer message...\n";
    return Request{"UNARY", "/UserService/GetUser", rawInput, {}};
}

bool GrpcHandler::validateRequest(const Request& /*request*/) {
    std::cout << "  [gRPC] Validating message against proto schema...\n";
    return true;
}

Response GrpcHandler::processRequest(const Request& request) {
    std::cout << compat::format("  [gRPC] Invoking service method: {}\n", request.path);
    return Response{200, "user_proto_bytes", "application/grpc"};
}

Response GrpcHandler::formatResponse(const Response& response) {
    std::cout << "  [gRPC] Serializing response to Protocol Buffer...\n";
    return response;
}

bool GrpcHandler::checkRateLimit(const Request&) {
    std::cout << "  [gRPC] Checking gRPC channel capacity...\n";
    return true;
}

// =============================================================================
// Demonstration
// =============================================================================

void demonstrate() {
    std::cout << "\n" << std::string(70, '=') << "\n";
    std::cout << "EXAMPLE 5: Network Protocol Handler\n";
    std::cout << std::string(70, '=') << "\n";

    // HTTP request
    auto httpHandler = std::make_unique<HttpHandler>();
    httpHandler->handleRequest("GET /api/users HTTP/1.1\r\nHost: example.com\r\n\r\n");

    // WebSocket message
    auto wsHandler = std::make_unique<WebSocketHandler>();
    wsHandler->handleRequest("Hello, WebSocket!");

    // gRPC call
    auto grpcHandler = std::make_unique<GrpcHandler>();
    grpcHandler->handleRequest("<protobuf_bytes>");
}

} // namespace NetworkProtocol

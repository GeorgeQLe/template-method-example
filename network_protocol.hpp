/**
 * Template Method Pattern (GoF) - Example 5: Network Protocol Handler
 * ====================================================================
 *
 * WHY TEMPLATE METHOD (not Strategy)?
 * ------------------------------------
 * This example demonstrates a FIXED REQUEST PIPELINE:
 * log -> parse -> authenticate -> validate -> rate-limit -> process -> format -> respond
 *
 * Template Method is the right choice here because:
 * 1. REQUEST PROCESSING ORDER is critical - auth MUST happen before processing
 * 2. ERROR HANDLING is centralized - base class provides createErrorResponse()
 * 3. CROSS-CUTTING CONCERNS (logging, auth, rate-limiting) are shared via hooks
 * 4. Protocol handlers share significant base logic (error codes, lifecycle)
 * 5. Each protocol is a COMPLETE IMPLEMENTATION, not a swappable piece
 *
 * Why NOT Strategy Pattern here?
 * - Protocols aren't interchangeable mid-connection
 * - Steps have dependencies (can't parse gRPC with HTTP parser)
 * - Shared error handling and logging across all protocols
 * - The pipeline structure is identical, only implementation varies
 *
 * CONTRAST: Strategy WOULD be better for:
 * - Compression algorithms (gzip, brotli, zstd) - truly interchangeable
 * - Serialization formats within a protocol - can swap JSON/YAML/XML
 * - Load balancing strategies (round-robin, least-connections)
 * Because those are ORTHOGONAL concerns that can be independently swapped.
 *
 * GoF Classification:
 * - AbstractClass: ProtocolHandler
 * - ConcreteClass: HttpHandler, WebSocketHandler, GrpcHandler
 * - Template Method: handleRequest()
 * - Primitive Operations: parseRequest(), validateRequest(), processRequest(), formatResponse()
 * - Hook Operations: logRequest(), logResponse(), authenticate(), checkRateLimit()
 */

#ifndef NETWORK_PROTOCOL_HPP
#define NETWORK_PROTOCOL_HPP

#include <string>
#include <vector>
#include <memory>
#include <utility>

namespace NetworkProtocol {

/**
 * Represents a generic network request.
 */
struct Request {
    std::string method;
    std::string path;
    std::string body;
    std::vector<std::pair<std::string, std::string>> headers;
};

/**
 * Represents a generic network response.
 */
struct Response {
    int statusCode{200};
    std::string body;
    std::string contentType{"text/plain"};
};

/**
 * Abstract base class for protocol handlers.
 *
 * The template method `handleRequest()` defines the request processing pipeline.
 * Different protocols implement parsing, validation, and response differently.
 */
class ProtocolHandler {
public:
    explicit ProtocolHandler(std::string protocolName);
    virtual ~ProtocolHandler() = default;

    /**
     * TEMPLATE METHOD
     * ---------------
     * Defines the request handling pipeline that all protocols follow.
     * The structure is fixed, but each step can be customized.
     */
    Response handleRequest(const std::string& rawInput);

protected:
    // -------------------------------------------------------------------------
    // PRIMITIVE OPERATIONS
    // -------------------------------------------------------------------------

    /**
     * Parse raw input into a structured Request.
     * Each protocol has its own message format.
     */
    [[nodiscard]] virtual Request parseRequest(const std::string& rawInput) = 0;

    /**
     * Validate that the request conforms to protocol rules.
     */
    [[nodiscard]] virtual bool validateRequest(const Request& request) = 0;

    /**
     * Process the request and generate a response.
     */
    [[nodiscard]] virtual Response processRequest(const Request& request) = 0;

    /**
     * Format the response according to protocol specification.
     */
    [[nodiscard]] virtual Response formatResponse(const Response& response) = 0;

    // -------------------------------------------------------------------------
    // HOOK METHODS
    // -------------------------------------------------------------------------

    /**
     * Log incoming request. Override for custom logging.
     */
    virtual void logRequest(const std::string& rawInput);

    /**
     * Log outgoing response. Override for custom logging.
     */
    virtual void logResponse(const Response& response);

    /**
     * Authenticate the request. Default allows all requests.
     */
    [[nodiscard]] virtual bool authenticate(const Request& request);

    /**
     * Check rate limiting. Default allows all requests.
     */
    [[nodiscard]] virtual bool checkRateLimit(const Request& request);

    // -------------------------------------------------------------------------
    // CONCRETE METHODS
    // -------------------------------------------------------------------------

    /**
     * Create an error response. Shared implementation.
     */
    [[nodiscard]] Response createErrorResponse(int code, const std::string& message);

    std::string protocolName_;
};

/**
 * HTTP protocol handler implementation.
 */
class HttpHandler : public ProtocolHandler {
public:
    HttpHandler();

protected:
    [[nodiscard]] Request parseRequest(const std::string& rawInput) override;
    [[nodiscard]] bool validateRequest(const Request& request) override;
    [[nodiscard]] Response processRequest(const Request& request) override;
    [[nodiscard]] Response formatResponse(const Response& response) override;
    [[nodiscard]] bool authenticate(const Request& request) override;
};

/**
 * WebSocket protocol handler implementation.
 */
class WebSocketHandler : public ProtocolHandler {
public:
    WebSocketHandler();

protected:
    [[nodiscard]] Request parseRequest(const std::string& rawInput) override;
    [[nodiscard]] bool validateRequest(const Request& request) override;
    [[nodiscard]] Response processRequest(const Request& request) override;
    [[nodiscard]] Response formatResponse(const Response& response) override;
    void logRequest(const std::string& rawInput) override;
};

/**
 * gRPC protocol handler implementation.
 */
class GrpcHandler : public ProtocolHandler {
public:
    GrpcHandler();

protected:
    [[nodiscard]] Request parseRequest(const std::string& rawInput) override;
    [[nodiscard]] bool validateRequest(const Request& request) override;
    [[nodiscard]] Response processRequest(const Request& request) override;
    [[nodiscard]] Response formatResponse(const Response& response) override;
    [[nodiscard]] bool checkRateLimit(const Request& request) override;
};

/**
 * Demonstration function that shows the pattern in action.
 */
void demonstrate();

} // namespace NetworkProtocol

#endif // NETWORK_PROTOCOL_HPP

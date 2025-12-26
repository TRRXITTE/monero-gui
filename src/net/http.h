// TRAAITT Compatibility Stub for net/http.h
// Minimal HTTP client stub for compilation

#pragma once

#include <string>
#include <functional>
#include <map>
#include <memory>
#include <chrono>

// Epee library compatibility stubs
namespace epee {
namespace net_utils {
namespace http {

using fields_list = std::vector<std::pair<std::string, std::string>>;

struct http_header_info {
    std::map<std::string, std::string> m_etc_fields;
    std::string m_content_length;
};

struct http_response_info {
    int m_response_code = 0;
    std::string m_body;
    http_header_info m_header_info;
};

class abstract_http_client {
public:
    virtual ~abstract_http_client() = default;
    virtual bool connect(const std::string& addr, int port, unsigned timeout) { return false; }
    virtual bool disconnect() { return false; }
    virtual bool is_connected() { return false; }
    virtual const http_response_info& get_response_info() const {
        static http_response_info info;
        return info;
    }
    virtual bool set_server(const std::string& address, const std::string& port, const fields_list& headers = fields_list()) { return false; }
    virtual bool invoke(const std::string& uri, const std::string& method, const std::string& body, std::chrono::milliseconds timeout, const http_response_info** response, const fields_list& headers = fields_list()) { return false; }
    virtual bool set_proxy(const std::string& address) { return true; }
};

class http_simple_client : public abstract_http_client {
public:
    virtual ~http_simple_client() = default;

    virtual bool set_server(const std::string& address, const std::string& port, const fields_list& headers) { return false; }
    virtual bool invoke_get(const std::string& uri, std::chrono::milliseconds timeout, const std::string& body, const http_response_info** response, const fields_list& headers) { return false; }
    virtual void wipe_response() {}
};

} // namespace http
} // namespace net_utils
} // namespace epee

namespace net {
namespace http {

class client : public epee::net_utils::http::abstract_http_client {
public:
    virtual ~client() = default;

    // HTTP request methods
    virtual bool get(const std::string& url) { return false; }
    virtual bool post(const std::string& url, const std::string& data) { return false; }
    virtual bool head(const std::string& url) { return false; }

    // Response handling
    virtual std::string getResponseBody() const { return ""; }
    virtual int getResponseCode() const { return 0; }
    virtual std::map<std::string, std::string> getResponseHeaders() const { return {}; }

    // Configuration
    virtual void setTimeout(int seconds) {}
    virtual void setUserAgent(const std::string& ua) {}
    virtual void setHeaders(const std::map<std::string, std::string>& headers) {}
    virtual bool set_proxy(const std::string& address) { return true; }

    // Progress callback
    using ProgressCallback = std::function<void(uint64_t downloaded, uint64_t total)>;
    virtual void setProgressCallback(ProgressCallback callback) {}

    // Epee compatibility
    virtual bool on_header(const epee::net_utils::http::http_response_info &headers) { return true; }
    virtual bool handle_target_data(std::string &piece_of_transfer) { return true; }
};

} // namespace http
} // namespace net

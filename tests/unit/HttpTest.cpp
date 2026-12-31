#include <gtest/gtest.h>

#include "net/Http.hpp"

namespace {

TEST(HttpTest, ParsesHttp11DefaultKeepAlive) {
    constexpr std::string_view raw = "GET /actuator/meminfo HTTP/1.1\r\n"
                                     "Host: 127.0.0.1:9090\r\n"
                                     "\r\n";

    const auto req = memd::net::parse_http_request(raw);
    EXPECT_EQ(req.path, "/actuator/meminfo");
    EXPECT_TRUE(req.keep_alive);
}

TEST(HttpTest, ParsesHttp11ExplicitCloseCaseInsensitive) {
    constexpr std::string_view raw = "GET /actuator/psi HTTP/1.1\r\n"
                                     "Host: localhost\r\n"
                                     "Connection: Close\r\n"
                                     "\r\n";

    const auto req = memd::net::parse_http_request(raw);
    EXPECT_EQ(req.path, "/actuator/psi");
    EXPECT_FALSE(req.keep_alive);
}

TEST(HttpTest, ParsesHttp10DefaultCloseAndExplicitKeepAlive) {
    constexpr std::string_view close_raw = "GET /a HTTP/1.0\r\n\r\n";
    const auto close_req = memd::net::parse_http_request(close_raw);
    EXPECT_EQ(close_req.path, "/a");
    EXPECT_FALSE(close_req.keep_alive);

    constexpr std::string_view ka_raw = "GET /a HTTP/1.0\r\n"
                                        "connection: Upgrade, Keep-Alive\r\n"
                                        "\r\n";
    const auto ka_req = memd::net::parse_http_request(ka_raw);
    EXPECT_EQ(ka_req.path, "/a");
    EXPECT_TRUE(ka_req.keep_alive);
}

TEST(HttpTest, RejectsNonGetAndMalformedRequests) {
    EXPECT_TRUE(memd::net::parse_http_request("POST /actuator/psi HTTP/1.1\r\n\r\n").path.empty());
    EXPECT_TRUE(memd::net::parse_http_request("GET  HTTP/1.1\r\n\r\n").path.empty());
    EXPECT_TRUE(memd::net::parse_http_request("GARBAGE").path.empty());
}

TEST(HttpTest, FormatsOkAndNotFoundResponses) {
    EXPECT_EQ(memd::net::create_http_response("{}", true), "HTTP/1.1 200 OK\r\n"
                                                           "Content-Type: application/json\r\n"
                                                           "Content-Length: 2\r\n"
                                                           "Connection: keep-alive\r\n\r\n{}");

    EXPECT_EQ(memd::net::create_http_response("{}", false), "HTTP/1.1 200 OK\r\n"
                                                            "Content-Type: application/json\r\n"
                                                            "Content-Length: 2\r\n"
                                                            "Connection: close\r\n\r\n{}");

    EXPECT_NE(memd::net::not_found_response(true).find("Connection: keep-alive"),
              std::string_view::npos);
    EXPECT_NE(memd::net::not_found_response(false).find("Connection: close"),
              std::string_view::npos);
}

} // namespace

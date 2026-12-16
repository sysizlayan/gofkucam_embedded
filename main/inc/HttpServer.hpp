#ifndef MAIN_INC_HTTPSERVER_HPP
#define MAIN_INC_HTTPSERVER_HPP

#include "ConnectionHandler.hpp"
#include "MqttHandler.hpp"
#include "esp_http_server.h"

class HttpServer
{
 public:
   HttpServer(const ConnectionHandler& connection, const MqttHandler& mqtt, GateController& gate);
   ~HttpServer();
   HttpServer(const HttpServer&) = delete;
   HttpServer& operator=(const HttpServer&) = delete;

   // Keep the server and its handler references alive until device restart.
   esp_err_t start();

 private:
   static esp_err_t index(httpd_req_t* request);
   static esp_err_t status(httpd_req_t* request);
   static esp_err_t open_gate(httpd_req_t* request);
   static esp_err_t close_gate(httpd_req_t* request);
   static esp_err_t gate_status(httpd_req_t* request);
   static esp_err_t command_gate(httpd_req_t* request, bool open);

   const ConnectionHandler& m_connection;
   const MqttHandler& m_mqtt;
   GateController& m_gate;
   httpd_handle_t m_server = nullptr;
};
#endif /* MAIN_INC_HTTPSERVER_HPP */

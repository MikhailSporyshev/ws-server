\
#define ASIO_STANDALONE
#include <websocketpp/config/asio_no_tls.hpp>
#include <websocketpp/server.hpp>

#include <chat.pb.h>

#include <iostream>

using Server = websocketpp::server<websocketpp::config::asio>;

int main() {
    Server s;
    s.clear_access_channels(websocketpp::log::alevel::all);
    s.set_access_channels(websocketpp::log::alevel::connect);
    s.set_access_channels(websocketpp::log::alevel::disconnect);

    s.init_asio();

    s.set_message_handler([&](websocketpp::connection_hdl hdl, Server::message_ptr msg) {
        chat::ChatMessage m;
        if (m.ParseFromString(msg->get_payload())) {
            std::cout << "[server] from " << m.user() << ": " << m.text() << "\n";
            m.set_text(std::string("[echo] ") + m.text());
            std::string out;
            m.SerializeToString(&out);
            s.send(hdl, out, websocketpp::frame::opcode::binary);
        } else {
            std::cerr << "[server] parse error\n";
        }
    });

    s.listen(9002);
    s.start_accept();
    std::cout << "server listening on ws://0.0.0.0:9002\n";
    s.run();
}

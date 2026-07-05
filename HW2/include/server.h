#ifndef SERVER_H
#define SERVER_H

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "client.h"

class Client;  // forward declaration (Client and Server reference each other)

class Server {
public:
    Server();

    std::shared_ptr<Client> add_client(std::string id);
    std::shared_ptr<Client> get_client(std::string id) const;
    double get_wallet(std::string id) const;

    static bool parse_trx(std::string trx, std::string& sender,
                          std::string& receiver, double& value);

    bool add_pending_trx(std::string trx, std::string signature) const;
    size_t mine();

private:
    std::map<std::shared_ptr<Client>, double> clients;

    // Free helper functions that need access to the private `clients` map.
    friend void show_wallets(const Server& server);
};

// Global mempool of not-yet-mined transactions (defined in server.cpp).
extern std::vector<std::string> pending_trxs;

void show_wallets(const Server& server);
void show_pending_transactions();

#endif  // SERVER_H

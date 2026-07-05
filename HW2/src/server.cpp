#include "server.h"

#include <iostream>
#include <random>
#include <sstream>
#include <stdexcept>

#include "client.h"
#include "crypto.h"

// Global mempool of pending (not yet mined) transactions.
std::vector<std::string> pending_trxs;

Server::Server() = default;

std::shared_ptr<Client> Server::add_client(std::string id) {
    // If the id is taken, append a random 4-digit suffix until it is unique.
    static std::mt19937 gen{std::random_device{}()};
    std::uniform_int_distribution<int> dist(1000, 9999);

    for (const auto& [client, wallet] : clients) {
        if (client->get_id() == id) {
            id += std::to_string(dist(gen));
            break;
        }
    }

    auto client{std::make_shared<Client>(id, *this)};
    clients[client] = 5.0;  // every new client starts with 5 coins
    return client;
}

std::shared_ptr<Client> Server::get_client(std::string id) const {
    for (const auto& [client, wallet] : clients)
        if (client->get_id() == id)
            return client;
    return nullptr;
}

double Server::get_wallet(std::string id) const {
    for (const auto& [client, wallet] : clients)
        if (client->get_id() == id)
            return wallet;
    return 0.0;
}

bool Server::parse_trx(std::string trx, std::string& sender,
                       std::string& receiver, double& value) {
    std::stringstream ss{trx};
    std::string part;
    std::vector<std::string> parts;
    while (std::getline(ss, part, '-'))
        parts.push_back(part);

    if (parts.size() != 3)
        throw std::runtime_error("parse_trx: malformed transaction string");

    sender = parts[0];
    receiver = parts[1];
    value = std::stod(parts[2]);
    return true;
}

bool Server::add_pending_trx(std::string trx, std::string signature) const {
    std::string sender, receiver;
    double value;
    parse_trx(trx, sender, receiver, value);

    auto sender_client{get_client(sender)};
    if (sender_client == nullptr)
        return false;

    // Authenticate the sender's signature over the transaction string.
    bool authentic{crypto::verifySignature(sender_client->get_publickey(), trx,
                                           signature)};
    if (!authentic)
        return false;

    // The sender must actually have the funds.
    if (get_wallet(sender) < value)
        return false;

    pending_trxs.push_back(trx);
    return true;
}

size_t Server::mine() {
    // Assemble the mempool from all pending transactions.
    std::string mempool;
    for (const auto& trx : pending_trxs)
        mempool += trx;

    // Ask clients for nonces until a proof-of-work with "000" in a row within
    // the first 10 hex characters is found (course-updated 3-zero difficulty).
    while (true) {
        for (const auto& [client, wallet] : clients) {
            size_t nonce{client->generate_nonce()};
            std::string hash{crypto::sha256(mempool + std::to_string(nonce))};
            if (hash.substr(0, 10).find("000") != std::string::npos) {
                std::cout << client->get_id() << std::endl;  // miner id

                // Reward the successful miner.
                clients[client] += 6.25;

                // Apply every pending transaction's effect.
                for (const auto& trx : pending_trxs) {
                    std::string sender, receiver;
                    double value;
                    parse_trx(trx, sender, receiver, value);
                    for (auto& [c, w] : clients) {
                        if (c->get_id() == sender)
                            w -= value;
                        if (c->get_id() == receiver)
                            w += value;
                    }
                }

                pending_trxs.clear();
                return nonce;
            }
        }
    }
}

void show_wallets(const Server& server) {
    std::cout << std::string(20, '*') << std::endl;
    for (const auto& client : server.clients)
        std::cout << client.first->get_id() << " : " << client.second
                  << std::endl;
    std::cout << std::string(20, '*') << std::endl;
}

void show_pending_transactions() {
    std::cout << std::string(20, '*') << std::endl;
    for (const auto& trx : pending_trxs)
        std::cout << trx << std::endl;
    std::cout << std::string(20, '*') << std::endl;
}

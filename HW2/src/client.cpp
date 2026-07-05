#include "client.h"

#include <random>
#include <string>

#include "server.h"

Client::Client(std::string id, const Server& server)
    : server{&server}, id{std::move(id)} {
    // Every client owns an RSA key pair used to sign its transactions.
    crypto::generate_key(public_key, private_key);
}

std::string Client::get_id() const { return id; }

std::string Client::get_publickey() const { return public_key; }

double Client::get_wallet() const { return server->get_wallet(id); }

std::string Client::sign(std::string txt) const {
    return crypto::signMessage(private_key, txt);
}

bool Client::transfer_money(std::string receiver, double value) const {
    // Reject transfers to unknown recipients or when the wallet is short.
    if (server->get_client(receiver) == nullptr)
        return false;
    if (get_wallet() < value)
        return false;

    std::string trx{id + "-" + receiver + "-" + std::to_string(value)};
    std::string signature{sign(trx)};
    return server->add_pending_trx(trx, signature);
}

size_t Client::generate_nonce() const {
    static std::mt19937 gen{std::random_device{}()};
    std::uniform_int_distribution<size_t> dist(0, 1'000'000);
    return dist(gen);
}

#include "client.h"

#include <algorithm>

std::vector<Client> clients;
std::vector<Interaction> interactions;
int next_client_id = 1;

Client* find_client_by_id(int id) {
    for (auto &c : clients) if (c.id == id) return &c;
    return nullptr;
}

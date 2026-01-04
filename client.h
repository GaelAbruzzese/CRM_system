#pragma once

#include <string>
#include <vector>

struct Interaction {
    int client_id;
    std::string type; // "contract" or "appointment"
    std::string details;
    std::string date;
};

struct Contact {
    int client_id;
    std::string kind;   // "email" or "phone"
    std::string subtype; // "home", "mobile", "work", etc.
    std::string value;   // actual email address or phone number
};

struct Client {
    int id;
    std::string first_name;
    std::string last_name;
    std::string date_of_birth; // YYYY-MM-DD
    std::string address;
    std::string policy_number;
    std::string notes;
    std::vector<Contact> contacts;
};

extern std::vector<Client> clients;
extern std::vector<Interaction> interactions;
extern int next_client_id;

Client* find_client_by_id(int id);

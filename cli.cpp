#include "cli.h"
#include "client.h"
#include "storage.h"

#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>

static void add_client() {
    Client c;
    c.id = next_client_id++;
    std::cout << "First name: "; std::getline(std::cin, c.first_name);
    std::cout << "Last name: "; std::getline(std::cin, c.last_name);
    std::cout << "Date of birth (YYYY-MM-DD): "; std::getline(std::cin, c.date_of_birth);
    std::cout << "Address: "; std::getline(std::cin, c.address);
    std::cout << "Policy number (optional): "; std::getline(std::cin, c.policy_number);
    std::cout << "Notes (optional): "; std::getline(std::cin, c.notes);
    clients.push_back(std::move(c));
    std::cout << "Client added with ID " << clients.back().id << "\n";
}

static void list_clients() {
    if (clients.empty()) { std::cout << "No clients.\n"; return; }
    std::cout << std::left << std::setw(6) << "ID" << std::setw(16) << "First" << std::setw(16) << "Last" << std::setw(12) << "DOB" << std::setw(16) << "Policy" << std::setw(30) << "Address" << "Notes\n";
    for (auto &c : clients) {
        std::cout << std::left << std::setw(6) << c.id << std::setw(16) << c.first_name << std::setw(16) << c.last_name << std::setw(12) << c.date_of_birth << std::setw(16) << c.policy_number << std::setw(30) << c.address << c.notes << "\n";
    }
}

static void modify_client() {
    std::cout << "Client ID to modify: ";
    int id; if (!(std::cin >> id)) { std::cin.clear(); std::string tmp; std::getline(std::cin,tmp); std::cout<<"Invalid input\n"; return; }
    std::string tmp; std::getline(std::cin, tmp);
    Client* c = find_client_by_id(id);
    if (!c) { std::cout << "Client not found\n"; return; }
    std::cout << "New first name (empty to keep): "; std::string s; std::getline(std::cin, s); if (!s.empty()) c->first_name = s;
    std::cout << "New last name (empty to keep): "; std::getline(std::cin, s); if (!s.empty()) c->last_name = s;
    std::cout << "New DOB (empty to keep): "; std::getline(std::cin, s); if (!s.empty()) c->date_of_birth = s;
    std::cout << "New address (empty to keep): "; std::getline(std::cin, s); if (!s.empty()) c->address = s;
    std::cout << "New policy number (empty to keep): "; std::getline(std::cin, s); if (!s.empty()) c->policy_number = s;
    std::cout << "New notes (empty to keep): "; std::getline(std::cin, s); if (!s.empty()) c->notes = s;
    std::cout << "Client updated.\n";
}

static void delete_client() {
    std::cout << "Client ID to delete: ";
    int id; if (!(std::cin >> id)) { std::cin.clear(); std::string tmp; std::getline(std::cin,tmp); std::cout<<"Invalid input\n"; return; }
    std::string tmp; std::getline(std::cin, tmp);
    auto it = std::remove_if(clients.begin(), clients.end(), [&](const Client &c){ return c.id == id; });
    if (it == clients.end()) { std::cout << "Client not found\n"; return; }
    clients.erase(it, clients.end());
    std::cout << "Client deleted.\n";
}

static void search_client() {
    std::cout << "Search term (name, policy, contact) or client ID: "; std::string term; std::getline(std::cin, term);
    // trim
    term.erase(0, term.find_first_not_of(" \t\r\n"));
    term.erase(term.find_last_not_of(" \t\r\n") + 1);
    if (term.empty()) { std::cout << "No search term provided\n"; return; }
    // if numeric, treat as client id
    bool is_number = true;
    for (char ch : term) if (!std::isdigit((unsigned char)ch)) { is_number = false; break; }
    if (is_number) {
        int id = std::stoi(term);
        Client* c = find_client_by_id(id);
        if (!c) { std::cout << "Client not found\n"; return; }
        std::cout << c->id << ": " << c->first_name << " " << c->last_name << " (" << c->policy_number << ")\n";
        std::cout << "  DOB: " << c->date_of_birth << "\n";
        std::cout << "  Address: " << c->address << "\n";
        if (!c->notes.empty()) std::cout << "  Notes: " << c->notes << "\n";
        if (!c->contacts.empty()) {
            std::cout << "  Contacts:\n";
            for (size_t i=0;i<c->contacts.size();++i) {
                auto &ct = c->contacts[i];
                std::cout << "    " << i << ": [" << ct.kind << "/" << ct.subtype << "] " << ct.value << "\n";
            }
        }
        bool anyIt = false;
        for (size_t i=0;i<interactions.size();++i) {
            auto &it = interactions[i];
            if (it.client_id != c->id) continue;
            if (!anyIt) { std::cout << "  Interactions:\n"; anyIt = true; }
            std::cout << "    " << i << ": [" << it.type << "] " << it.date << " - " << it.details << "\n";
        }
        return;
    }
    std::transform(term.begin(), term.end(), term.begin(), ::tolower);
    bool found = false;
    for (auto &c : clients) {
        std::string full = c.first_name + " " + c.last_name + " " + c.policy_number + " " + c.notes;
        std::string lower = full; std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
        bool matched = lower.find(term) != std::string::npos;
        if (!matched) {
            for (auto &ct : c.contacts) {
                std::string v = ct.value; std::transform(v.begin(), v.end(), v.begin(), ::tolower);
                if (v.find(term) != std::string::npos) { matched = true; break; }
            }
        }
        if (matched) {
            std::cout << c.id << ": " << c.first_name << " " << c.last_name << " (" << c.policy_number << ")\n";
            // list contacts for this client
            if (!c.contacts.empty()) {
                std::cout << "  Contacts:\n";
                for (size_t i=0;i<c.contacts.size();++i) {
                    auto &ct = c.contacts[i];
                    std::cout << "    " << i << ": [" << ct.kind << "/" << ct.subtype << "] " << ct.value << "\n";
                }
            }
            // list interactions for this client
            bool anyIt = false;
            for (size_t i=0;i<interactions.size();++i) {
                auto &it = interactions[i];
                if (it.client_id != c.id) continue;
                if (!anyIt) { std::cout << "  Interactions:\n"; anyIt = true; }
                std::cout << "    " << i << ": [" << it.type << "] " << it.date << " - " << it.details << "\n";
            }
            found = true;
        }
    }
    if (!found) std::cout << "No matches.\n";
}

static void add_interaction() {
    std::cout << "Client ID: "; int id; if (!(std::cin >> id)) { std::cin.clear(); std::string t; std::getline(std::cin,t); std::cout<<"Invalid input\n"; return; }
    std::string tmp; std::getline(std::cin, tmp);
    Client* c = find_client_by_id(id);
    if (!c) { std::cout << "Client not found\n"; return; }
    Interaction it;
    it.client_id = id;
    std::cout << "Type (contract/appointment): "; std::getline(std::cin, it.type);
    std::cout << "Date: "; std::getline(std::cin, it.date);
    std::cout << "Details: "; std::getline(std::cin, it.details);
    interactions.push_back(std::move(it));
    std::cout << "Interaction added.\n";
}

static void list_interactions() {
    if (interactions.empty()) { std::cout << "No interactions.\n"; return; }
    std::cout << "Filter by client ID or name (empty = all): ";
    std::string f; std::getline(std::cin, f);
    auto trim = [](std::string &s){ s.erase(0, s.find_first_not_of(" \t\r\n")); if (!s.empty()) s.erase(s.find_last_not_of(" \t\r\n")+1); };
    trim(f);
    std::vector<size_t> idxs;
    if (f.empty()) {
        idxs.resize(interactions.size());
        for (size_t i=0;i<interactions.size();++i) idxs[i]=i;
    } else {
        bool isn = true; for (char ch: f) if (!std::isdigit((unsigned char)ch)) { isn = false; break; }
        if (isn) {
            int id = std::stoi(f);
            for (size_t i=0;i<interactions.size();++i) if (interactions[i].client_id == id) idxs.push_back(i);
        } else {
            std::string low = f; std::transform(low.begin(), low.end(), low.begin(), ::tolower);
            for (size_t i=0;i<interactions.size();++i) {
                Client* c = find_client_by_id(interactions[i].client_id);
                if (!c) continue;
                std::string name = c->first_name + " " + c->last_name;
                std::string ln = name; std::transform(ln.begin(), ln.end(), ln.begin(), ::tolower);
                if (ln.find(low) != std::string::npos) idxs.push_back(i);
            }
        }
    }
    if (idxs.empty()) { std::cout << "No interactions found.\n"; return; }
    for (size_t k=0;k<idxs.size();++k) {
        size_t i = idxs[k];
        auto &it = interactions[i];
        Client* c = find_client_by_id(it.client_id);
        std::string name = c ? (c->first_name + " " + c->last_name) : "<unknown>";
        std::cout << i << ": (Client " << it.client_id << " - " << name << ") [" << it.type << "] " << it.date << " - " << it.details << "\n";
    }
}

static void delete_interaction() {
    std::cout << "Interaction index to delete (global index): "; int idx; if (!(std::cin >> idx)) { std::cin.clear(); std::string t; std::getline(std::cin,t); std::cout<<"Invalid input\n"; return; }
    std::string tmp; std::getline(std::cin, tmp);
    if (idx < 0 || idx >= (int)interactions.size()) { std::cout << "Invalid index\n"; return; }
    interactions.erase(interactions.begin() + idx);
    std::cout << "Interaction deleted.\n";
}

// Contact management
static void add_contact() {
    std::cout << "Client ID: "; int id; if (!(std::cin >> id)) { std::cin.clear(); std::string t; std::getline(std::cin,t); std::cout<<"Invalid input\n"; return; }
    std::string tmp; std::getline(std::cin, tmp);
    Client* c = find_client_by_id(id);
    if (!c) { std::cout << "Client not found\n"; return; }
    Contact ct; ct.client_id = id;
    std::cout << "Kind (email/phone): "; std::getline(std::cin, ct.kind);
    std::cout << "Subtype (home/mobile/work): "; std::getline(std::cin, ct.subtype);
    std::cout << "Value: "; std::getline(std::cin, ct.value);
    c->contacts.push_back(std::move(ct));
    std::cout << "Contact added.\n";
}

static void list_contacts() {
    std::cout << "Filter by client ID or name (empty = all): ";
    std::string f; std::getline(std::cin, f);
    auto trim = [](std::string &s){ s.erase(0, s.find_first_not_of(" \t\r\n")); if (!s.empty()) s.erase(s.find_last_not_of(" \t\r\n")+1); };
    trim(f);
    bool any = false;
    if (f.empty()) {
        for (auto &c : clients) {
            for (size_t i=0;i<c.contacts.size();++i) {
                auto &ct = c.contacts[i];
                std::cout << "Client " << c.id << " (" << c.first_name << " " << c.last_name << "): [" << ct.kind << "/" << ct.subtype << "] " << ct.value << "\n";
                any = true;
            }
        }
    } else {
        bool isn = true; for (char ch: f) if (!std::isdigit((unsigned char)ch)) { isn = false; break; }
        if (isn) {
            int id = std::stoi(f);
            Client* c = find_client_by_id(id);
            if (c) {
                for (size_t i=0;i<c->contacts.size();++i) {
                    auto &ct = c->contacts[i];
                    std::cout << "Client " << c->id << " (" << c->first_name << " " << c->last_name << "): [" << ct.kind << "/" << ct.subtype << "] " << ct.value << "\n";
                    any = true;
                }
            }
        } else {
            std::string low = f; std::transform(low.begin(), low.end(), low.begin(), ::tolower);
            for (auto &c : clients) {
                std::string name = c.first_name + " " + c.last_name;
                std::string ln = name; std::transform(ln.begin(), ln.end(), ln.begin(), ::tolower);
                if (ln.find(low) != std::string::npos) {
                    for (size_t i=0;i<c.contacts.size();++i) {
                        auto &ct = c.contacts[i];
                        std::cout << "Client " << c.id << " (" << c.first_name << " " << c.last_name << "): [" << ct.kind << "/" << ct.subtype << "] " << ct.value << "\n";
                        any = true;
                    }
                }
            }
        }
    }
    if (!any) std::cout << "No contacts.\n";
}

static void delete_contact() {
    std::cout << "Client ID: "; int id; if (!(std::cin >> id)) { std::cin.clear(); std::string t; std::getline(std::cin,t); std::cout<<"Invalid input\n"; return; }
    std::string tmp; std::getline(std::cin, tmp);
    Client* c = find_client_by_id(id);
    if (!c) { std::cout << "Client not found\n"; return; }
    std::cout << "Contact index to delete: "; int idx; if (!(std::cin >> idx)) { std::cin.clear(); std::string t; std::getline(std::cin,t); std::cout<<"Invalid input\n"; return; }
    std::getline(std::cin, tmp);
    if (idx < 0 || idx >= (int)c->contacts.size()) { std::cout << "Invalid index\n"; return; }
    c->contacts.erase(c->contacts.begin() + idx);
    std::cout << "Contact deleted.\n";
}

static void print_menu() {
    std::cout << "\nCommands:\n";
    std::cout << " 1) add client\n";
    std::cout << " 2) list clients\n";
    std::cout << " 3) modify client\n";
    std::cout << " 4) delete client\n";
    std::cout << " 5) search client\n";
    std::cout << " 6) add interaction\n";
    std::cout << " 7) list interactions\n";
    std::cout << " 8) delete interaction\n";
    std::cout << " 9) add contact\n";
    std::cout << " 10) list contacts\n";
    std::cout << " 11) delete contact\n";
    // show save/load last before exit
    std::cout << " 12) save\n";
    std::cout << " 13) load\n";
    std::cout << " 0) exit\n";
}

void run_cli() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(&std::cout);
    std::cout << "\nWelcome - data is organized into three parts:\n";
    std::cout << " - Clients: identity and policy info\n";
    std::cout << " - Contacts: phone numbers and email addresses (linked to clients)\n";
    std::cout << " - Interactions: appointments or contracts (linked to clients)\n";
    std::cout << "Use the menu below to view or modify clients, contacts, and interactions.\n";
    while (true) {
        print_menu();
        std::cout << "Enter choice: ";
        int choice;
        if (!(std::cin >> choice)) { std::cin.clear(); std::string t; std::getline(std::cin, t); std::cout << "Invalid choice\n"; continue; }
        std::string tmp; std::getline(std::cin, tmp);
        auto prompt_path = [&](const std::string &msg, const std::string &def)->std::string{
            std::cout << msg << " (default: " << def << "): ";
            std::string s; std::getline(std::cin, s);
            if (s.empty()) return def;
            return s;
        };
        switch (choice) {
            case 1: add_client(); break;
            case 2: list_clients(); break;
            case 3: modify_client(); break;
            case 4: delete_client(); break;
            case 5: search_client(); break;
            case 6: add_interaction(); break;
            case 7: list_interactions(); break;
            case 8: delete_interaction(); break;
            case 9: add_contact(); break;
            case 10: list_contacts(); break;
            case 11: delete_contact(); break;
            case 12: {
                std::string cfile = prompt_path("Clients file to save to", "clients.csv");
                std::string ctfile = prompt_path("Contacts file to save to", "contacts.csv");
                std::string ifile = prompt_path("Interactions file to save to", "interactions.csv");
                save_to_files(cfile, ctfile, ifile);
                break; }
            case 13: {
                std::string cfile = prompt_path("Clients file to load", "CRM_data/sample_clients.csv");
                std::string ctfile = prompt_path("Contacts file to load", "CRM_data/sample_contacts.csv");
                std::string ifile = prompt_path("Interactions file to load", "CRM_data/sample_interactions.csv");
                load_from_files(cfile, ctfile, ifile);
                break; }
            case 0: std::cout << "Goodbye\n"; return;
            default: std::cout << "Unknown choice\n"; break;
        }
    }
}

#include "storage.h"
#include "client.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

static std::vector<std::string> split_csv_line(const std::string &line) {
    std::vector<std::string> out;
    std::string cur;
    bool in_quotes = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (in_quotes) {
            if (ch == '"') {
                // look ahead for escaped quote
                if (i + 1 < line.size() && line[i+1] == '"') { cur.push_back('"'); ++i; }
                else in_quotes = false;
            } else cur.push_back(ch);
        } else {
            if (ch == '"') { in_quotes = true; }
            else if (ch == ',') { out.push_back(cur); cur.clear(); }
            else cur.push_back(ch);
        }
    }
    out.push_back(cur);
    return out;
}

void save_to_files(const std::string &clients_file, const std::string &contacts_file, const std::string &interactions_file) {
    std::ofstream fc(clients_file);
    std::ofstream fcontacts(contacts_file);
    std::ofstream fi(interactions_file);
    if (!fc || !fcontacts || !fi) { std::cout << "Failed to open output files\n"; return; }
    fc << "id,first_name,last_name,date_of_birth,address,policy_number,notes\n";
    auto quote = [](const std::string &s){
        std::string out = s;
        // escape existing quotes
        size_t pos = 0;
        while ((pos = out.find('"', pos)) != std::string::npos) { out.insert(pos, "\""); pos += 2; }
        if (out.find(',') != std::string::npos || out.find('"') != std::string::npos)
            return std::string("\"") + out + "\"";
        return out;
    };
    for (auto &c : clients) {
        fc << c.id << "," << quote(c.first_name) << "," << quote(c.last_name) << "," << quote(c.date_of_birth) << "," << quote(c.address) << "," << quote(c.policy_number) << "," << quote(c.notes) << "\n";
        for (auto &ct : c.contacts) {
            fcontacts << ct.client_id << "," << quote(ct.kind) << "," << quote(ct.subtype) << "," << quote(ct.value) << "\n";
        }
    }
    for (auto &it : interactions) {
        fi << it.client_id << "," << quote(it.type) << "," << quote(it.details) << "," << quote(it.date) << "\n";
    }
    std::cout << "Saved to " << clients_file << ", " << contacts_file << " and " << interactions_file << "\n";
}

void load_from_files(const std::string &clients_file, const std::string &contacts_file, const std::string &interactions_file) {
    std::ifstream fc(clients_file);
    std::ifstream fcontacts(contacts_file);
    std::ifstream fi(interactions_file);
    if (!fc) { std::cout << clients_file << " not found\n"; return; }
    clients.clear(); interactions.clear(); next_client_id = 1;
    std::string line;
    std::getline(fc, line); // header
    while (std::getline(fc, line)) {
        if (line.empty()) continue;
        auto parts = split_csv_line(line);
        if (parts.size() < 7) continue;
        Client c;
        c.id = std::stoi(parts[0]);
        c.first_name = parts[1];
        c.last_name = parts[2];
        c.date_of_birth = parts[3];
        c.address = parts[4];
        c.policy_number = parts[5];
        c.notes = parts[6];
        clients.push_back(std::move(c));
        next_client_id = std::max(next_client_id, clients.back().id + 1);
    }
    int contacts_count = 0;
    if (fcontacts) {
        while (std::getline(fcontacts, line)) {
            if (line.empty()) continue;
            auto parts = split_csv_line(line);
            if (parts.size() < 4) continue;
            int cid = std::stoi(parts[0]);
            Client* c = find_client_by_id(cid);
            if (!c) continue;
            Contact ct; ct.client_id = cid; ct.kind = parts[1]; ct.subtype = parts[2]; ct.value = parts[3];
            c->contacts.push_back(std::move(ct));
            ++contacts_count;
        }
    }
    if (fi) {
        while (std::getline(fi, line)) {
            if (line.empty()) continue;
            auto parts = split_csv_line(line);
            if (parts.size() < 4) continue;
            Interaction it; it.client_id = std::stoi(parts[0]); it.type = parts[1]; it.details = parts[2]; it.date = parts[3];
            interactions.push_back(std::move(it));
        }
    }
    std::cout << "Loaded " << clients.size() << " clients, " << contacts_count << " contacts and " << interactions.size() << " interactions\n";
}

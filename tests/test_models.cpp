#include <iostream>
#include <string>
#include "../client.h"

int main() {
    int failures = 0;

    clients.clear();
    interactions.clear();
    next_client_id = 1;

    // Test: find_client_by_id and basic fields
    Client c;
    c.id = 42;
    c.first_name = "Test";
    c.last_name = "User";
    clients.push_back(c);

    Client* p = find_client_by_id(42);
    if (!p) { std::cout << "FAIL: find_client_by_id returned null\n"; return 1; }
    if (p->first_name != "Test") { std::cout << "FAIL: first_name mismatch\n"; failures++; }
    if (p->last_name != "User") { std::cout << "FAIL: last_name mismatch\n"; failures++; }

    // Test: contacts on client
    Contact ct; ct.client_id = 42; ct.kind = "email"; ct.subtype = "home"; ct.value = "t@example.com";
    p->contacts.push_back(ct);
    if (p->contacts.size() != 1) { std::cout << "FAIL: contacts size\n"; failures++; }

    // Test: interactions global vector
    Interaction it; it.client_id = 42; it.type = "appointment"; it.date = "2026-01-04"; it.details = "Checkup";
    interactions.push_back(it);
    if (interactions.size() != 1) { std::cout << "FAIL: interactions size\n"; failures++; }

    if (failures == 0) std::cout << "All tests passed\n";
    else std::cout << failures << " test(s) failed\n";
    return failures;
}

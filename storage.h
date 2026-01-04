#pragma once

#include <string>

void save_to_files(const std::string &clients_file = "clients.csv",
				   const std::string &contacts_file = "contacts.csv",
				   const std::string &interactions_file = "interactions.csv");

void load_from_files(const std::string &clients_file = "CRM_data/sample_clients.csv",
					 const std::string &contacts_file = "CRM_data/sample_contacts.csv",
					 const std::string &interactions_file = "CRM_data/sample_interactions.csv");

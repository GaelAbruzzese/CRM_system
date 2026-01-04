ProfessionAI CLI — Client & Interaction Manager

Overview
- Small command-line program to manage clients (insurance-style), contacts, and interactions.
- Data is persisted in three CSV files: `clients.csv`, `contacts.csv`, `interactions.csv`.

Build (Windows / PowerShell)

```powershell
# from project root
g++ -std=c++17 *.cpp -o output/main.exe
```

Run

```powershell
# from project root
.\\output\\main.exe
```

Quick examples

- Load existing data (if present): choose the `load` menu option.
 - Load existing data (if present): choose the `load` menu option. By default the program loads the provided sample files named `sample_clients.csv`, `sample_contacts.csv`, and `sample_interactions.csv`.
- List all clients: choose `list clients`.
- Add a client:
  - choose `add client`, then follow prompts (first name, last name, DOB, address, policy number, notes).
- Add a contact for a client:
  - choose `add contact`, enter the client id when prompted, then enter contact type (email/phone) and value.
- Add an interaction (appointment/contract):
  - choose `add interaction`, enter client id, date, type, and notes.
- Search for a client by name or policy number:
  - choose `search client`; results include matching client's contacts and interactions.
- List all interactions or contacts:
  - choose `list interactions` or `list contacts` to view every record (client names are shown alongside interactions).
  - Both commands accept an optional filter: when selected you can enter a client ID or a client name (or leave empty to show all). The filter accepts numeric client IDs or partial/full name matches.
- Save data to CSV files:
 - Save data to CSV files:
  - choose `save` (this is listed last in the menu, just before `exit`). By default the program will write to `clients.csv`, `contacts.csv`, and `interactions.csv` so your sample files are not overwritten.
  - The save/load functions accept explicit filenames when called from code: `save_to_files(clientsFile, contactsFile, interactionsFile)` and `load_from_files(clientsFile, contactsFile, interactionsFile)`. The CLI uses the default filenames.
- Exit:
  - choose `exit` or `0`.

Notes
- The menu shows `save` and `load` as the last operations before `exit` to make it easy to persist or restore state before leaving.
- CSV quoting is handled but complex edge-cases (embedded newlines, tricky quoting) may need a more robust CSV library.

Sample files included in the `CRM_data/` folder:
- `sample_clients.csv` — example clients (loaded by default)
- `sample_contacts.csv` — example contacts (loaded by default)
- `sample_interactions.csv` — example interactions (loaded by default)

Quick interactive example

1) Start the program:

```powershell
.\\output\\main.exe
```

2) Load the bundled sample data (menu option `13` by default): the program will report how many clients/contacts/interactions were loaded. When loading you may press Enter to accept the default sample file path (under `CRM_data/`) or provide a custom path.

3) List clients (`2`) to see addresses and notes displayed properly (addresses containing commas are handled).

4) Add or edit records as needed, then choose `12` to save. You will be prompted for output filenames; press Enter to accept the defaults (`clients.csv`, `contacts.csv`, `interactions.csv`).

Menu options (detailed)
- `1) add client` — interactively add a new client (first name, last name, DOB, address, policy number, notes).
- `2) list clients` — print a table of all clients including Notes and Address columns.
- `3) modify client` — update a client's fields by ID (press Enter to keep existing values).
- `4) delete client` — remove a client by ID (also removes their contacts in-memory).
- `5) search client` — search by name, policy, or contact; you may also enter a numeric client ID to view a single client's full details, contacts, and interactions.
- `6) add interaction` — add a contract/appointment linked to a client (by ID).
- `7) list interactions` — list interactions. You will be asked for an optional client filter (ID or name); leave empty to list all interactions.
- `8) delete interaction` — delete an interaction by its global index printed in the `list interactions` view.
- `9) add contact` — add an email/phone contact to a client (by ID).
- `10) list contacts` — list contacts; you will be asked for an optional client filter (ID or name); leave empty to list all contacts.
- `11) delete contact` — delete a contact by client ID and contact index.
- `12) save` — save current data; you will be prompted for three output file paths (defaults: `clients.csv`, `contacts.csv`, `interactions.csv`). The default save filenames are chosen to avoid overwriting the bundled samples.
- `13) load` — load data from CSV files; you will be prompted for three input paths (defaults: `CRM_data/sample_clients.csv`, `CRM_data/sample_contacts.csv`, `CRM_data/sample_interactions.csv`).
- `0) exit` — quit the program.

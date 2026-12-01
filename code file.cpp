//ADIL
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <cstdlib>
#include <new>
using namespace std;

const int NC = 6, NS = 4, STAFF_CAP = 30;
const string CAT[NC]  = {"Fire", "Medical", "Security", "Electrical", "Plumbing", "IT/Equipment"};
const string STAT[NS] = {"Open", "Assigned", "In Progress", "Closed"};
const string PRI[4]   = {"Critical", "High", "Medium", "Low"};

// ---- Lab 11 / 12: structures and nested structures ----
struct Date   { int d, m, y; };
struct Person { int id; string name, dept, phone; };
struct Request {
    int id; string category, desc; int priority; string status;
    Person reporter;      // nested structure
    Date date;            // nested structure
    int staffId;          // -1 = nobody assigned
};
struct Staff { int id; string name, skill; bool free; };

// ---------------- helpers (Lab 10: string class) ----------------
string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    return s.substr(a, s.find_last_not_of(" \t\r\n") - a + 1);
}
bool digits(const string& s) { return !s.empty() && s.find_first_not_of("0123456789") == string::npos; }

string ask(const string& p) {                  // Lab 3: while loop for validation
    string s;
    while (true) {
        cout << p;
        if (!getline(cin, s)) exit(0);
        s = trim(s);
        if (s.empty()) { cout << "  Error: input cannot be empty." << endl; continue; }
        for (size_t i = 0; i < s.size(); i++) if (s[i] == '|') s[i] = '/';   // '|' separates file fields
        return s;
    }
}
int askInt(const string& p, int lo, int hi) {
    while (true) {
        string s = ask(p);
        if (digits(s) && s.size() <= 9) { int v = stoi(s); if (v >= lo && v <= hi) return v; }
        cout << "  Error: enter a whole number between " << lo << " and " << hi << "." << endl;
    }
}
int indexOf(const string names[], int n, const string& v) {
    for (int i = 0; i < n; i++) if (names[i] == v) return i;
    return -1;
}

// ---------------- Lab 5: four function types ----------------
void banner() {                                 // Type 1: no params, no return
    cout << "==============================================================" << endl
         << "  SMART CAMPUS OPERATIONS & EMERGENCY RESPONSE MANAGEMENT" << endl
         << "==============================================================" << endl;
}
void menu() {                                   // Type 1
    cout << endl << "---------------------- MAIN MENU ----------------------" << endl
         << " 1. Add request        2. Display all requests" << endl << " 3. Search requests    4. Update request" << endl
         << " 5. Assign staff       6. Close request" << endl << " 7. Staff management    8. Summary report" << endl
         << " 9. Save and exit" << endl << "-------------------------------------------------------" << endl;
}
int chooseCategory() {                          // Type 3: no params, returns value
    for (int i = 0; i < NC; i++) cout << "  " << i + 1 << ". " << CAT[i] << endl;
    return askInt("Choose category (1-6): ", 1, NC) - 1;
}
Date today() {                                  // Type 3
    time_t t = time(nullptr);
    tm* lt = localtime(&t);
    Date x = {lt->tm_mday, lt->tm_mon + 1, lt->tm_year + 1900};
    return x;
}
int priorityFor(int cat) {                      // Type 4: params + return (Lab 2: switch)
    switch (cat) {
        case 0: case 1: return 1;               // Fire, Medical -> Critical
        case 2: case 3: return 2;               // Security, Electrical -> High
        case 4: return 3;                       // Plumbing -> Medium
        default: return 4;                      // IT -> Low
    }
}

// Lab 13: BY VALUE - read-only copy, original cannot change
void showRequest(Request r) {                   // Type 2: params, no return
    cout << endl << "  ---- Request #" << r.id << " ----" << endl
         << "  Category    : " << r.category << endl << "  Description : " << r.desc << endl
         << "  Priority    : " << r.priority << " (" << PRI[r.priority - 1] << ")" << endl
         << "  Status      : " << r.status << endl
         << "  Reported by : " << r.reporter.name << " (ID " << r.reporter.id << ", "
         << r.reporter.dept << ", " << r.reporter.phone << ")" << endl
         << "  Reported on : " << r.date.d << "-" << r.date.m << "-" << r.date.y << endl
         << "  Assigned to : " << (r.staffId == -1 ? string("nobody yet") : "Staff ID " + to_string(r.staffId)) << endl;
}
// Lab 13: BY CONST REFERENCE - no copy, no modification
void printRow(const Request& r) {
    string d = r.desc.size() > 28 ? r.desc.substr(0, 26) + ".." : r.desc;
    cout << left << setw(6) << r.id << setw(14) << r.category << setw(10) << PRI[r.priority - 1]
         << setw(13) << r.status << setw(30) << d << r.reporter.name << endl;
}
void header() {
    cout << endl << left << setw(6) << "ID" << setw(14) << "Category" << setw(10) << "Priority"
         << setw(13) << "Status" << setw(30) << "Description" << "Reporter" << endl << string(80, '-') << endl;
}
void staffRow(const Staff& s) {
    cout << left << setw(6) << s.id << setw(22) << s.name << setw(14) << s.skill << (s.free ? "Available" : "Busy") << endl;
}
// Lab 13: BY REFERENCE - changes the original record
void setStatus(Request& r, const string& st) { r.status = st; }

// ---------------- Lab 6: recursion ----------------
// Base cases: end of array (-1) or id found (index). Recursive case: search the rest.
int findReq(const Request* a, int n, int id, int i = 0) {
    if (i >= n) return -1;
    if (a[i].id == id) return i;
    return findReq(a, n, id, i + 1);
}
// Base case: end of array -> 0. Recursive case: this record + count of the rest.
int countStatus(const Request* a, int n, const string& st, int i = 0) {
    if (i >= n) return 0;
    return (a[i].status == st ? 1 : 0) + countStatus(a, n, st, i + 1);
}
int findStaff(const Staff* s, int n, int id) {
    for (int i = 0; i < n; i++) if (s[i].id == id) return i;
    return -1;
}

// ---------------- Lab 6: overloaded search (compiler picks by argument types) ----------------
int search(const Request* a, int n, int id) {                                  // int
    int i = findReq(a, n, id);
    if (i < 0) { cout << "  No request with ID " << id << "." << endl; return 0; }
    showRequest(a[i]);
    return 1;
}
int search(const Request* a, int n, const string& cat) {                        // string
    int f = 0;
    for (int i = 0; i < n; i++) if (a[i].category == cat) { if (!f++) header(); printRow(a[i]); }
    if (!f) cout << "  No requests in category '" << cat << "'." << endl;
    return f;
}
int search(const Request* a, int n, const string& cat, int pr) {                // string + int
    int f = 0;
    for (int i = 0; i < n; i++)
        if (a[i].category == cat && a[i].priority == pr) { if (!f++) header(); printRow(a[i]); }
    if (!f) cout << "  No matching requests." << endl;
    return f;
}
int searchStatus(const Request* a, int n, const string& st) {
    int f = 0;
    for (int i = 0; i < n; i++) if (a[i].status == st) { if (!f++) header(); printRow(a[i]); }
    if (!f) cout << "  No requests with status '" << st << "'." << endl;
    return f;
}

// ---------------- file handling (Lab 10) ----------------
void save(const Request* a, int n, const Staff* s, int sn) {
    ofstream rf("requests.txt"), sf("staff.txt");
    for (int i = 0; i < n; i++)
        rf << a[i].id << '|' << a[i].category << '|' << a[i].desc << '|' << a[i].priority << '|' << a[i].status << '|'
           << a[i].reporter.id << '|' << a[i].reporter.name << '|' << a[i].reporter.dept << '|' << a[i].reporter.phone << '|'
           << a[i].date.d << '|' << a[i].date.m << '|' << a[i].date.y << '|' << a[i].staffId << endl;
    for (int i = 0; i < sn; i++)
        sf << s[i].id << '|' << s[i].name << '|' << s[i].skill << '|' << (s[i].free ? 1 : 0) << endl;
}
int split(const string& line, string f[], int max) {
    stringstream ss(line); int k = 0;
    while (k < max && getline(ss, f[k], '|')) k++;
    return k;
}
void loadStaff(Staff* s, int& sn) {
    ifstream in("staff.txt");
    if (!in) {                                   // missing file -> default staff
        cout << "  [Info] staff.txt not found. Creating default staff." << endl;
        const string names[NC] = {"Kamran Ali", "Dr. Ayesha Khan", "Zafar Iqbal", "Ahmed Raza", "Imran Shah", "Usman Tariq"};
        for (int i = 0; i < NC; i++) s[sn++] = {301 + i, names[i], CAT[i], true};
        return;
    }
    string line, f[4];
    while (getline(in, line) && sn < STAFF_CAP) {
        line = trim(line);
        if (line.empty()) continue;
        try {
            if (split(line, f, 4) != 4 || indexOf(CAT, NC, f[2]) < 0 || findStaff(s, sn, stoi(f[0])) >= 0) throw 1;
            s[sn++] = {stoi(f[0]), f[1], f[2], f[3] == "1"};
        } catch (...) { cout << "  [Warning] Skipped invalid staff record." << endl; }
    }
}
void loadRequests(Request* a, int& n, int cap) {
    ifstream in("requests.txt");
    if (!in) { cout << "  [Info] requests.txt not found. Starting empty." << endl; return; }
    string line, f[13];
    while (getline(in, line)) {
        line = trim(line);
        if (line.empty()) continue;
        if (n >= cap) { cout << "  [Warning] Capacity reached; remaining records not loaded." << endl; break; }
        try {
            if (split(line, f, 13) != 13 || indexOf(CAT, NC, f[1]) < 0 || indexOf(STAT, NS, f[4]) < 0) throw 1;
            Request r;
            r.id = stoi(f[0]); r.category = f[1]; r.desc = f[2]; r.priority = stoi(f[3]); r.status = f[4];
            r.reporter = {stoi(f[5]), f[6], f[7], f[8]};
            r.date = {stoi(f[9]), stoi(f[10]), stoi(f[11])};
            r.staffId = stoi(f[12]);
            if (r.priority < 1 || r.priority > 4 || findReq(a, n, r.id) >= 0) throw 1;   // invalid / duplicate
            a[n++] = r;
        } catch (...) { cout << "  [Warning] Skipped invalid or duplicate request record." << endl; }
    }
}


//Arham khan
void addRequest(Request* a, int& n, int cap, Staff* s, int sn) {
    cout << endl << "=== ADD REQUEST ===" << endl;
    if (n >= cap) { cout << "  Error: storage full (" << cap << ")." << endl; return; }
    Request r;
    r.id = 1001;
    for (int i = 0; i < n; i++) if (a[i].id >= r.id) r.id = a[i].id + 1;

    int c = chooseCategory();
    r.category = CAT[c];
    r.desc = ask("Description: ");
    r.reporter.id = askInt("Requester ID (1-99999): ", 1, 99999);
    r.reporter.name = ask("Requester name: ");
    r.reporter.dept = ask("Department: ");
    do {
        r.reporter.phone = ask("Phone (7-15 digits): ");
    } while (!(digits(r.reporter.phone) && r.reporter.phone.size() >= 7 && r.reporter.phone.size() <= 15)
             && (cout << "  Error: invalid phone." << endl));

    r.priority = priorityFor(c);
    cout << "Suggested priority: " << r.priority << " (" << PRI[r.priority - 1] << ")" << endl;
    int p = askInt("Enter 1-4 to override, or 0 to keep: ", 0, 4);
    if (p != 0) r.priority = p;
    r.status = "Open"; r.staffId = -1; r.date = today();

    if (r.priority == 1) {                       // Lab 2/4: nested decision
        bool done = false;
        for (int i = 0; i < sn && !done; i++) {
            if (s[i].free && s[i].skill == r.category) {
                s[i].free = false; r.staffId = s[i].id; setStatus(r, "Assigned"); done = true;
                cout << "  CRITICAL: auto-assigned to " << s[i].name << "." << endl;
            }
        }
        if (!done) cout << "  CRITICAL: no " << r.category << " staff free! Escalate to control room." << endl;
    } else if (r.priority == 2) cout << "  HIGH priority: assign staff soon." << endl;
    else cout << "  Request queued." << endl;

    a[n++] = r;
    cout << "  Request #" << r.id << " saved." << endl;
}

void displayAll(const Request* a, int n) {
    if (n == 0) { cout << endl << "  No requests yet." << endl; return; }
    header();
    for (const Request* p = a; p < a + n; p++) printRow(*p);   // Lab 9: pointer traversal
    cout << "  Total: " << n << " request(s)" << endl;
}

void searchMenu(const Request* a, int n) {
    cout << endl << "=== SEARCH ===" << endl << " 1. By ID" << endl << " 2. By category" << endl << " 3. By status" << endl << " 4. By category + priority" << endl;
    switch (askInt("Choose (1-4): ", 1, 4)) {
        case 1: search(a, n, askInt("Request ID: ", 1, 999999)); break;               // int overload
        case 2: search(a, n, CAT[chooseCategory()]); break;                            // string overload
        case 3:
            for (int i = 0; i < NS; i++) cout << "  " << i + 1 << ". " << STAT[i] << endl;
            searchStatus(a, n, STAT[askInt("Choose status (1-4): ", 1, 4) - 1]); break;
        case 4: {
            string c = CAT[chooseCategory()];
            search(a, n, c, askInt("Priority (1=Critical..4=Low): ", 1, 4));            // string+int overload
        }
    }
}

int pickRequest(const Request* a, int n) {       // asks for ID, returns index or -1
    if (n == 0) { cout << "  No requests available." << endl; return -1; }
    int i = findReq(a, n, askInt("Request ID: ", 1, 999999));
    if (i < 0) cout << "  Error: request ID not found." << endl;
    return i;
}

void updateRequest(Request* a, int n) {
    cout << endl << "=== UPDATE REQUEST ===" << endl;
    int i = pickRequest(a, n);
    if (i < 0) return;
    Request& r = a[i];
    if (r.status == "Closed") { cout << "  Error: request is closed." << endl; return; }
    cout << " 1. Mark In Progress" << endl << " 2. Change priority" << endl;
    if (askInt("Choose (1-2): ", 1, 2) == 1) {
        if (r.staffId == -1) cout << "  Error: assign staff first." << endl;
        else if (r.status == "In Progress") cout << "  Already In Progress." << endl;
        else { setStatus(r, "In Progress"); cout << "  Status updated." << endl; }
    } else {
        r.priority = askInt("New priority (1=Critical..4=Low): ", 1, 4);
        cout << "  Priority updated." << endl;
    }
}

void assignStaff(Request* a, int n, Staff* s, int sn) {
    cout << endl << "=== ASSIGN STAFF ===" << endl;
    int i = pickRequest(a, n);
    if (i < 0) return;
    Request& r = a[i];
    if (r.status == "Closed") { cout << "  Error: request is closed." << endl; return; }
    if (r.staffId != -1) { cout << "  Error: already assigned to staff " << r.staffId << "." << endl; return; }

    int found = 0;
    cout << "  Available " << r.category << " staff:" << endl;
    for (int k = 0; k < sn; k++) if (s[k].free && s[k].skill == r.category) { cout << "    "; staffRow(s[k]); found++; }
    if (!found) { cout << "  Error: no available staff." << endl; return; }

    while (true) {
        int id = askInt("Staff ID (0 to cancel): ", 0, 99999);
        if (id == 0) { cout << "  Cancelled." << endl; return; }
        int k = findStaff(s, sn, id);
        if (k >= 0 && s[k].free && s[k].skill == r.category) {
            s[k].free = false; r.staffId = id; setStatus(r, "Assigned");
            cout << "  Assigned to " << s[k].name << "." << endl;
            return;
        }
        cout << "  Error: pick an ID from the list." << endl;
    }
}

void closeRequest(Request* a, int n, Staff* s, int sn) {
    cout << endl << "=== CLOSE REQUEST ===" << endl;
    int i = pickRequest(a, n);
    if (i < 0) return;
    if (a[i].status == "Closed") { cout << "  Error: already closed." << endl; return; }
    setStatus(a[i], "Closed");
    int k = findStaff(s, sn, a[i].staffId);
    if (k >= 0) { s[k].free = true; cout << "  " << s[k].name << " is available again." << endl; }
    cout << "  Request #" << a[i].id << " closed." << endl;
}

void staffMenu(Staff* s, int& sn) {
    cout << endl << "=== STAFF ===" << endl << " 1. Add staff" << endl << " 2. Display staff" << endl;
    if (askInt("Choose (1-2): ", 1, 2) == 2) {
        cout << endl << left << setw(6) << "ID" << setw(22) << "Name" << setw(14) << "Skill" << "Status" << endl;
        for (int i = 0; i < sn; i++) staffRow(s[i]);
        return;
    }
    if (sn >= STAFF_CAP) { cout << "  Error: staff list full." << endl; return; }
    int id = askInt("New staff ID (1-99999): ", 1, 99999);
    if (findStaff(s, sn, id) >= 0) { cout << "  Error: staff ID already exists." << endl; return; }
    string name = ask("Name: ");
    s[sn++] = {id, name, CAT[chooseCategory()], true};
    cout << "  Staff added." << endl;
}

// ---------------- Lab 4 / 8: 2D array report ----------------
void printReport(ostream& out, const Request* a, int n, const Staff* s, int sn) {
    int m[NC][NS] = {};                          // 2D: category x status
    int byPri[4] = {};                           // 1D: priority totals
    for (int i = 0; i < n; i++) {
        m[indexOf(CAT, NC, a[i].category)][indexOf(STAT, NS, a[i].status)]++;
        byPri[a[i].priority - 1]++;
    }
    out << endl << "============ CAMPUS OPERATIONS SUMMARY REPORT ============" << endl << "Total requests: " << n << endl << endl
        << left << setw(15) << "Category";
    for (int j = 0; j < NS; j++) out << setw(13) << STAT[j];
    out << "Total" << endl << string(72, '-') << endl;
    for (int i = 0; i < NC; i++) {               // nested loops
        int row = 0;
        out << left << setw(15) << CAT[i];
        for (int j = 0; j < NS; j++) { out << setw(13) << m[i][j]; row += m[i][j]; }
        out << row << endl;
    }
    out << endl << "By priority:" << endl;
    for (int p = 0; p < 4; p++) out << "  " << left << setw(10) << PRI[p] << ": " << byPri[p] << endl;
    int closed = countStatus(a, n, "Closed"), open = countStatus(a, n, "Open"), freeS = 0;
    for (int i = 0; i < sn; i++) if (s[i].free) freeS++;
    double pct = n > 0 ? 100.0 * closed / n : 0.0;                              // Lab 1: arithmetic
    out << endl << "Closed: " << closed << " (" << fixed << setprecision(1) << pct << "%)" << endl;
    out.unsetf(ios::fixed);
    out << "Unassigned (Open): " << open << endl << "Staff available: " << freeS << " of " << sn
        << endl << "==========================================================" << endl;
}
void report(const Request* a, int n, const Staff* s, int sn) {
    printReport(cout, a, n, s, sn);
    ofstream f("report.txt");
    printReport(f, a, n, s, sn);
    cout << "  Report saved to report.txt." << endl;
}

// ---------------- main ----------------
int main() {
    banner();
    int cap = askInt("Maximum requests to manage (10-500): ", 10, 500);

    // Lab 9: runtime-sized dynamic memory
    Request* reqs = new (nothrow) Request[cap];
    Staff* staff = new (nothrow) Staff[STAFF_CAP];
    if (!reqs || !staff) { cout << "Memory allocation failed." << endl; delete[] reqs; delete[] staff; return 1; }

    int n = 0, sn = 0;
    loadStaff(staff, sn);
    loadRequests(reqs, n, cap);
    cout << "Loaded " << n << " request(s), " << sn << " staff." << endl;

    int ch;
    do {                                         // Lab 3: do-while menu loop
        menu();
        ch = askInt("Enter choice (1-9): ", 1, 9);
        switch (ch) {
            case 1: addRequest(reqs, n, cap, staff, sn); break;
            case 2: displayAll(reqs, n); break;
            case 3: searchMenu(reqs, n); break;
            case 4: updateRequest(reqs, n); break;
            case 5: assignStaff(reqs, n, staff, sn); break;
            case 6: closeRequest(reqs, n, staff, sn); break;
            case 7: staffMenu(staff, sn); break;
            case 8: report(reqs, n, staff, sn); break;
        }
        save(reqs, n, staff, sn);                // auto-save after every action
    } while (ch != 9);

    delete[] reqs;                               // Lab 9: free memory
    delete[] staff;
    reqs = nullptr; staff = nullptr;
    cout << "Goodbye. Stay safe!" << endl;
    return 0;
}


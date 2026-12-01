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
# CP-project


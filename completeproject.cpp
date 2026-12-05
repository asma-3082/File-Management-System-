#include<iostream>
#include<fstream>
#include<string>
#include<windows.h>
using namespace std;
const int mx = 100;    // max items (files + folders)
const int capacity = 2000;  // storage capacity in bytes
// Item arrays: index 0 is the home folder
string name[mx], text[mx], password[mx];   // name, text, password ("-" = no password)
bool direc[mx];                  // true = folder
int par[mx], state[mx];             // parent index, state (0 = ok, 1 = in bin, 2 = deleted forever)
int n = 0, cur = 0;              // item count, current folder
string user, datafile;
// ----- Colors -----
// 7 = white, 8 = gray, 10 = green, 11 = cyan, 12 = red, 13 = pink, 14 = yellow
void color(int c) { SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c); }
void ok(string m) { color(10); cout << m << endl; color(7); }     // success message (green)
void error(string m) { color(12); cout << m << endl; color(7); }    // error message (red)
void title(string m) { color(11); cout << "\n===== " << m << " =====\n"; color(7); } // heading (cyan)
// ----- Helpers -----
int num() {                      // read a number safely
    int x;
    if (!(cin >> x)) x = -1;
    cin.clear();
    cin.ignore(1000, '\n');
    return x;
}
string ask(string msg) {         // yellow question, white answer
    color(14); cout << msg; color(7);
    string s;
    getline(cin, s);
    return s;
}
bool alive(int i) {              // item and all its parents are not deleted
    while (i != 0) {
        if (state[i] != 0) return false;
        i = par[i];
    }
    return true;
}
bool inside(int j, int i) {      // is j inside folder i?
    while (j != 0) {
        if (j == i) return true;
        j = par[j];
    }
    return i == 0;
}
string getpath(int i) {
    if (i == 0) return "/";
    string s = "";
    while (i != 0) {
        s = "/" + name[i] + s;
        i = par[i];
    }
    return s;
}
int size(int i) {             // file size, or total size of folder
    if (!direc[i]) return (int)text[i].length();
    int s = 0;
    for (int j = 1; j < n; j++)
        if (!direc[j] && alive(j) && inside(j, i))
            s += (int)text[j].length();
    return s;
}
int find(int p, string s) {  // find item by name inside folder p
    for (int i = 1; i < n; i++)
        if (par[i] == p && state[i] == 0 && name[i] == s)
            return i;
    return -1;
}
int gopath(string p) {           // "/docs/work" -> index, -1 if wrong
    int c = 0;
    string s = "";
    p += "/";
    for (int i = 0; i < (int)p.length(); i++) {
        if (p[i] != '/') { s += p[i]; continue; }
        if (s == "") continue;
        c = find(c, s);
        if (c < 0 || !direc[c]) return -1;
        s = "";
    }
    return c;
}
int additem(string s, bool d, int p) {
    if (n >= mx) { error("System full!"); return -1; }
    name[n] = s; direc[n] = d; par[n] = p;
    state[n] = 0; password[n] = "-"; text[n] = "";
    return n++;
}
bool validname(int p, string s) {
    if (s == "" || s.find(' ') != string::npos) {
        error("Name cannot be empty or have spaces!");
        return false;
    }
    if (find(p, s) != -1) {  // same name already in this folder
        error("Name already exists!");
        return false;
    }
    return true;
}
int pick() {                     // ask a name in current folder
    int i = find(cur, ask("Name: "));
    if (i < 0) error("Not found!");
    return i;
}
bool unlock(int i) {             // ask password if item is locked
    if (password[i] == "-" || ask("Password: ") == password[i]) return true;
    error("Wrong password!");
    return false;
}
// ----- File handling -----
void save() {
    ofstream file(datafile);
    file << n << endl;
    for (int i = 0; i < n; i++)
        file << name[i] << " " << direc[i] << " " << par[i] << " "
        << state[i] << " " << password[i] << " " << text[i] << endl;
}
void load() {
    n = 0;
    cur = 0;
    ifstream file(datafile);
    if (!(file >> n) || n < 1 || n > mx) {      // new user: only home folder
        n = 0;
        additem("home", true, 0);
        return;
    }
    for (int i = 0; i < n; i++) {
        file >> name[i] >> direc[i] >> par[i] >> state[i] >> password[i];
        getline(file, text[i]);                   // rest of the line is the text
        if (text[i] != "") text[i].erase(0, 1);     // remove the space before text
    }
}
// ----- Features -----
void makeitem(bool d) {
    string s = ask(d ? "Folder name: " : "File name: ");
    if (!validname(cur, s)) return;
    int i = additem(s, d, cur);
    if (i < 0) return;
    if (!d) text[i] = ask("Enter text: ");
    ok("Created!");
}
void openfolder() {
    int i = pick();
    if (i < 0) return;
    if (!direc[i]) { error("Not a folder!"); return; }
    if (unlock(i)) cur = i;
}
void list() {
    int count = 0;
    color(11); cout << "Name\tType\tSize\n"; color(7);
    for (int i = 1; i < n; i++)
        if (par[i] == cur && state[i] == 0) {
            color(direc[i] ? 14 : 7);           // folders yellow, files white
            cout << name[i] << "\t" << (direc[i] ? "Folder" : "File") << "\t" << size(i);
            if (password[i] != "-") { color(13); cout << " [locked]"; }
            cout << endl;
            count++;
        }
    color(8);
    if (count == 0) cout << "(empty)\n";
    color(7);
}
void view() {
    int i = pick();
    if (i < 0) return;
    if (direc[i]) { error("It is a folder!"); return; }
    if (!unlock(i)) return;
    color(8); cout << "-----\n";
    color(7); cout << text[i] << "\n";
    color(8); cout << "-----\n"; color(7);
}
void edit() {
    int i = pick();
    if (i < 0) return;
    if (direc[i]) { error("It is a folder!"); return; }
    if (!unlock(i)) return;
    color(14); cout << "1.Overwrite 2.Append: "; color(7);
    int c = num();
    string t = ask("Enter text: ");
    if (c == 2) text[i] += " " + t;
    else text[i] = t;
    ok("Saved!");
}
void rename() {
    int i = pick();
    if (i < 0 || !unlock(i)) return;
    string s = ask("New name: ");
    if (!validname(cur, s)) return;
    name[i] = s;
    ok("Renamed!");
}
void copy() {                // copy a file to another folder
    int i = pick();
    if (i < 0) return;
    if (direc[i]) { error("Only files can be copied!"); return; }
    if (!unlock(i)) return;
    int f = gopath(ask("Destination path (e.g. /docs or /): "));
    if (f < 0) { error("Folder not found!"); return; }
    string s = name[i];
    if (find(f, s) != -1) s += "_copy";
    int k = additem(s, false, f);
    if (k < 0) return;
    text[k] = text[i];
    password[k] = password[i];
    ok("Copied!");
}
void moveitem() {
    int i = pick();
    if (i < 0 || !unlock(i)) return;
    int f = gopath(ask("Destination path (e.g. /docs or /): "));
    if (f < 0) { error("Folder not found!"); return; }
    if (inside(f, i)) { error("Cannot move into itself!"); return; } // stops a folder becoming its own parent
    if (find(f, name[i]) != -1) { error("Same name exists there!"); return; }
    par[i] = f;
    ok("Moved!");
}
void del() {                     // delete -> recycle bin
    int i = pick();
    if (i < 0 || !unlock(i)) return;
    state[i] = 1;
    ok("Moved to recycle bin!");
}
void recyclebin() {
    int c;
    do {
        int id[mx], k = 0;
        title("RECYCLE BIN");
        for (int i = 1; i < n; i++)  // home (index 0) can never be deleted
            if (state[i] == 1) id[k++] = i;
        if (k == 0) { color(8); cout << "(empty)\n"; color(7); }
        for (int i = 0; i < k; i++)
            cout << i + 1 << ". " << name[id[i]] << (direc[id[i]] ? " (Folder)" : " (File)") << endl;
        color(14); cout << "1.Restore 2.Empty bin 0.Back: "; color(7);
        c = num();
        if (c == 1 && k > 0) {
            color(14); cout << "Item number: "; color(7);
            int x = num();
            if (x < 1 || x > k) { error("Invalid!"); continue; }
            int i = id[x - 1];
            if (!alive(par[i])) par[i] = 0;                    // old folder is gone -> home
            if (find(par[i], name[i]) != -1) name[i] += "_r";  // name taken
            state[i] = 0;
            ok("Restored!");
        }
        else if (c == 2) {
            for (int i = 0; i < k; i++) state[id[i]] = 2;
            ok("Bin emptied!");
        }
    } while (c != 0);
}
void search() {
    string s = ask("Search: ");
    int found = 0;
    for (int i = 1; i < n; i++)
        if (alive(i) && name[i].find(s) != string::npos) {
            color(10); cout << getpath(i);
            color(8);  cout << (direc[i] ? "  (Folder)" : "  (File)") << endl;
            found++;
        }
    color(7);
    if (found == 0) error("Nothing found!");
}
void storage() {
    int used = size(0);       // 1 letter = 1 byte
    int len = used >= capacity ? 20 : used * 20 / capacity;
    cout << "Used: " << used << " / " << capacity << " bytes\n[";
    color(len < 16 ? 10 : 12);   // green, or red when more than 80% full
    cout << string(len, '#');
    color(8); cout << string(20 - len, '-');
    color(7); cout << "]\n";
}
void tree(int p, int d) {        // recursion
    for (int i = 1; i < n; i++)
        if (par[i] == p && state[i] == 0) {
            color(direc[i] ? 14 : 11);          // folders yellow, files cyan
            cout << string(d * 3, ' ') << (direc[i] ? "[+] " : "- ") << name[i] << endl;
            if (direc[i]) tree(i, d + 1);       // deeper folder = more spaces
        }
    color(7);
}
void lockitem() {                // set or remove password
    int i = pick();
    if (i < 0 || !unlock(i)) return;
    string p = ask("New password (empty to remove): ");
    if (p.find(' ') != string::npos) { error("No spaces allowed!"); return; }
    password[i] = (p == "") ? "-" : p;
    ok(p == "" ? "Password removed!" : "Password set!");
}
// ----- Login / Register -----
bool login() {
    string u = ask("Username: "), p = ask("Password: "), x, y;
    ifstream file("users.txt");
    while (file >> x >> y)
        if (x == u && y == p) { user = u; return true; }
    return false;
}
void registeruser() {
    string u = ask("New username: "), x, y;
    if (u == "" || u.find(' ') != string::npos) {
        error("Invalid username (no spaces, not empty)!");
        return;
    }
    ifstream file("users.txt");
    while (file >> x >> y)
        if (x == u) { error("Username already taken!"); return; }
    file.close();
    string p = ask("New password: ");
    if (p == "" || p.find(' ') != string::npos) {
        error("Invalid password (no spaces, not empty)!");
        return;
    }
    ofstream out("users.txt", ios::app);
    out << u << " " << p << endl;
    ok("Account created! Now login.");
}
bool auth() {                    // true = logged in, false = exit
    while (true) {
        title("WELCOME");
        cout << "1. Register\n2. Login\n0. Exit\n";
        color(14); cout << "Choice: "; color(7);
        int c = num();
        if (c == 1) registeruser();
        else if (c == 2) {
            if (login()) {
                datafile = user + "_data.txt";
                ok("Login successful!");
                return true;
            }
            error("Wrong username or password!");
        }
        else if (c == 0) return false;
        else error("Invalid choice!");
    }
}
int main() {
    while (auth()) {
        load();
        int c;
        do {
            title("FILE MANAGER");
            color(10); cout << "User: " << user << "   Path: " << getpath(cur) << endl; color(7);
            cout << "1.New folder  \n2.New file  \n3.Open folder  \n4.Back  \n5.Home\n"
                << "6.List  \n7.View  \n8.Edit  \n9.Rename  \n10.Copy  \n11.Move\n"
                << "12.Delete  \n13.Recycle bin  \n14.Search  \n15.Storage  \n16.Tree\n"
                << "17.Lock/Unlock  \n18.Logout  \n0.Save & exit\n";
            color(14); cout << "Choice: "; color(7);
            c = num();
            switch (c) {
            case 1: makeitem(true); break;
            case 2: makeitem(false); break;
            case 3: openfolder(); break;
            case 4: if (cur != 0) cur = par[cur]; else error("Already at home!"); break;
            case 5: cur = 0; break;
            case 6: list(); break;
            case 7: view(); break;
            case 8: edit(); break;
            case 9: rename(); break;
            case 10: copy(); break;
            case 11: moveitem(); break;
            case 12: del(); break;
            case 13: recyclebin(); break;
            case 14: search(); break;
            case 15: storage(); break;
            case 16: color(14); cout << "/ (home)\n"; tree(0, 1); break;
            case 17: lockitem(); break;
            case 18: ok("Logged out!"); break;
            case 0: ok("Data saved. Bye!"); break;
            default: error("Invalid choice!");
            }
        } while (c != 0 && c != 18);
        save();
        if (c == 0) return 0;
    }
    return 0;
}
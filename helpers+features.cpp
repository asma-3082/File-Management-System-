#include<iostream>
#include<fstream>
#include<string>
using namespace std;
const int mx = 100;    
const int capacity = 2000;  
string name[mx], text[mx], password[mx];  
bool direc[mx];                  
int par[mx], state[mx];           
int n = 0, cur = 0;             
string user, datafile;
int num() {                     
    int x;
    if (!(cin >> x)) x = -1;
    cin.clear();
    cin.ignore(1000, '\n');
    return x;
}
string ask(string msg) {         
    cout << msg; 
    string s;
    getline(cin, s);
    return s;
}
bool alive(int i) {              
    while (i != 0) {
        if (state[i] != 0) return false;
        i = par[i];
    }
    return true;
}
bool inside(int j, int i) {      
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
int size(int i) {             
    if (!direc[i]) return (int)text[i].length();
    int s = 0;
    for (int j = 1; j < n; j++)
        if (!direc[j] && alive(j) && inside(j, i))
            s += (int)text[j].length();
    return s;
}
int find(int p, string s) 
{ 

    for (int i = 1; i < n; i++)
        if (par[i] == p && state[i] == 0 && name[i] == s)
            return i;
    return -1;
}
int gopath(string p) {           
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
    if (n >= mx) { 
     cout<<"System full!"; 
        return -1; }
    name[n] = s; 
    direc[n] = d;
    par[n] = p;
    state[n] = 0;
    password[n] = "-";
    text[n] = "";
    return n++;
}
bool validname(int p, string s) {
    if (s == "" || s.find(' ') != string::npos) {
        cout<<"Name cannot be empty or have spaces!";
        return false;
    }
    if (find(p, s) != -1) { 
        cout<<"Name already exists!";
        return false;
    }
    return true;
}
int pick() {                    
    int i = find(cur, ask("Name: "));
    if (i < 0) 
     cout<<"Not found!";
    return i;
}
bool unlock(int i) {            
    if (password[i] == "-" || ask("Password: ") == password[i]) return true;
    cout<<"Wrong password!";
    return false;
}

//features
void makeitem(bool d) {
    string s = ask(d ? "Folder name: " : "File name: ");
    if (!validname(cur, s)) return;
    int i = additem(s, d, cur);
    if (i < 0) return;
    if (!d) text[i] = ask("Enter text: ");
    cout<<"Created!";
}
void openfolder() {
    int i = pick();
    if (i < 0) return;
    if (!direc[i]) { 
        cout<<"Not a folder!";
        return; }
    if (unlock(i)) cur = i;
}
void list() {
    int count = 0;
   cout << "Name\tType\tSize\n"; 
    for (int i = 1; i < n; i++)
        if (par[i] == cur && state[i] == 0) 
        {
            cout << name[i] << "\t" << (direc[i] ? "Folder" : "File") << "\t" << size(i);
            if (password[i] != "-") { 
                cout << " [locked]"; 
            }
            cout << endl;
            count++;
        }

    if (count == 0) cout << "(empty)\n";
   
}
void view() {
    int i = pick();
    if (i < 0) return;
    if (direc[i]) {
        cout<<"It is a folder!"; 
        return;
    }
    if (!unlock(i)) return;
    cout << "-----\n";
     cout << text[i] << "\n";
    cout << "-----\n"; 
}
void edit() {
    int i = pick();
    if (i < 0) return;
    if (direc[i]) 
    {
        cout<<"It is a folder!"; 
        return;
    }
    if (!unlock(i))
        return;
    cout << "1.Overwrite 2.Append: "; 
    int c = num();
    string t = ask("Enter text: ");
    if (c == 2) text[i] += " " + t;
    else text[i] = t;
   cout<<"Saved!";
}
void rename() {
    int i = pick();
    if (i < 0 || !unlock(i)) return;
    string s = ask("New name: ");
    if (!validname(cur, s)) return;
    name[i] = s;
    cout<<"Renamed!";
}
void copy() {               
    int i = pick();
    if (i < 0) return;
    if (direc[i]) 
    { 
        cout<<"Only files can be copied!"; 
        return; 
    }
    if (!unlock(i)) 
        return;
    int f = gopath(ask("Destination path (e.g. /docs or /): "));
    if (f < 0) 
    { 
       cout<<"Folder not found!";
        return; 
    }
    string s = name[i];
    if (find(f, s) != -1) s += "_copy";
    int k = additem(s, false, f);
    if (k < 0) return;
    text[k] = text[i];
    password[k] = password[i];
    cout<<"Copied!";
}
int main()
{
    name[0] = "";
    direc[0] = true;
    par[0] = 0;
    state[0] = 0;
    password[0] = "-";
    n = 1;
    cur = 0;
    int choice = -1;
    while (choice != 0)
    {
        cout << "\n[" << getpath(cur) << "]\n";           
        cout << "1.Make folder  2.Make file  3.Open folder  4.List\n"
            << "5.View file    6.Edit file   7.Rename       8.Copy\n"
            << "9.Go up        10.Info       0.Exit\n";
        cout << "Choice: ";
        choice = num();                                      
        if (choice == 1) makeitem(true);                     
        else if (choice == 2) makeitem(false);
        else if (choice == 3) openfolder();                 
        else if (choice == 4) list();                        
        else if (choice == 5) view();
        else if (choice == 6) edit();
        else if (choice == 7) rename();
        else if (choice == 8) copy();                        
        else if (choice == 9) cur = par[cur];               
        else if (choice == 10)
        {
            string s = ask("Item name to inspect: ");        
            int i = find(cur, s);                           
            if (i < 0)
                cout << "Not found!\n";
            else
            {
                cout << "Path: " << getpath(i) << endl;      
                cout << "Size: " << size(i) << endl;        
                cout << "Alive: " << (alive(i) ? "yes" : "no") << endl;                 
                cout << "Inside current folder: " << (inside(i, cur) ? "yes" : "no") << endl; 
            }
            int g = gopath(ask("Folder path to test (e.g. /docs or /): "));   
            if (g < 0) cout << "Path not found!\n";
            else cout << "Path exists: " << getpath(g) << endl;
        }
        else if (choice != 0)
            cout << "Invalid choice!\n";
    }

    cout << "Goodbye!\n";
    return 0;
}
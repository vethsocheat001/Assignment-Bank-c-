// include guard
#ifndef TRANSACTION_LOG_H
#define TRANSACTION_LOG_H

#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <iomanip>
#include "Mybankheader.h"
using namespace std;

extern UINT originalCP;

struct TxRecord {
    string username;
    string type;   
    double amount;
    double balanceAfter;
    string counterpart;
    string timestamp;
    TxRecord* next;
    TxRecord() : amount(0), balanceAfter(0), next(nullptr) {}
};

struct AdminRecord {
    string adminAction; 
    string targetUser;
    string detail;
    string timestamp;
    AdminRecord* next;
    AdminRecord() : next(nullptr) {}
};

class TransactionLog {
private:
    TxRecord*   head;
    AdminRecord* adminHead;
    int count;

    void writeStr(ofstream& ofs, const string& s) const {
        size_t len = s.size();
        ofs.write((char*)&len, sizeof(len));
        ofs.write(s.c_str(), len);
    }

    bool readStr(ifstream& ifs, string& s) {
        size_t len = 0;
        ifs.read((char*)&len, sizeof(len));
        if (ifs.eof() || ifs.fail() || len > 500) return false;
        char buf[512]; buf[0]='\0';
        ifs.read(buf, len);
        if (ifs.fail()) return false;
        buf[len]='\0'; s=buf; return true;
    }

public:
    TransactionLog() : head(nullptr), adminHead(nullptr), count(0) {}
    ~TransactionLog() { clearTx(); clearAdmin(); }

    void clearTx() {
        TxRecord* c = head;
        while (c) { TxRecord* n = c->next; delete c; c = n; }
        head = nullptr; count = 0;
    }
    void clearAdmin() {
        AdminRecord* c = adminHead;
        while (c) { AdminRecord* n = c->next; delete c; c = n; }
        adminHead = nullptr;
    }

    void add(const string& user, const string& type,
             double amount, double balAfter,
             const string& counterpart = "") {
        TxRecord* r  = new TxRecord();
        r->username   = user;
        r->type       = type;
        r->amount     = amount;
        r->balanceAfter = balAfter;
        r->counterpart  = counterpart;
        time_t t = time(nullptr);
        char buf[32];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&t));
        r->timestamp = buf;
        r->next = head; head = r; count++;
    }
    
    void addAdmin(const string& action, const string& target, const string& detail = "") {
        AdminRecord* r = new AdminRecord();
        r->adminAction = action;
        r->targetUser  = target;
        r->detail      = detail;
        time_t t = time(nullptr);
        char buf[32];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&t));
        r->timestamp = buf;
        r->next = adminHead; adminHead = r;
    }

    int       getCount() const { return count; }
    TxRecord* getHead()  const { return head;  }
    AdminRecord* getAdminHead() const { return adminHead; }

    void saveToFile(const string& filename) const {
        ofstream ofs(filename, ios::binary | ios::trunc);
        for (TxRecord* t = head; t; t = t->next) {
            writeStr(ofs, t->username);
            writeStr(ofs, t->type);
            ofs.write((char*)&t->amount,       sizeof(t->amount));
            ofs.write((char*)&t->balanceAfter, sizeof(t->balanceAfter));
            writeStr(ofs, t->counterpart);
            writeStr(ofs, t->timestamp);
        }
        ofs.close();
    }

    void loadFromFile(const string& filename) {
        clearTx();
        ifstream ifs(filename, ios::binary);
        if (!ifs) return;
        while (true) {
            string user, type, cp, ts;
            double amt=0, bal=0;
            if (!readStr(ifs,user)) break;
            if (!readStr(ifs,type)) break;
            ifs.read((char*)&amt, sizeof(amt)); if (ifs.fail()) break;
            ifs.read((char*)&bal, sizeof(bal)); if (ifs.fail()) break;
            if (!readStr(ifs,cp)) break;
            if (!readStr(ifs,ts)) break;
            TxRecord* r = new TxRecord();
            r->username = user; r->type = type;
            r->amount = amt; r->balanceAfter = bal;
            r->counterpart = cp; r->timestamp = ts;
            r->next = head; head = r; count++;
        }
        ifs.close();
    }

    void saveAdminLog(const string& filename) const {
        ofstream ofs(filename, ios::binary | ios::trunc);
        for (AdminRecord* r = adminHead; r; r = r->next) {
            writeStr(ofs, r->adminAction);
            writeStr(ofs, r->targetUser);
            writeStr(ofs, r->detail);
            writeStr(ofs, r->timestamp);
        }
        ofs.close();
    }

    void loadAdminLog(const string& filename) {
        clearAdmin();
        ifstream ifs(filename, ios::binary);
        if (!ifs) return;
        while (true) {
            string act, tgt, det, ts;
            if (!readStr(ifs,act)) break;
            if (!readStr(ifs,tgt)) break;
            if (!readStr(ifs,det)) break;
            if (!readStr(ifs,ts))  break;
            AdminRecord* r = new AdminRecord();
            r->adminAction = act; r->targetUser = tgt;
            r->detail = det; r->timestamp = ts;
            r->next = adminHead; adminHead = r;
        }
        ifs.close();
    }

    void showHistory(const string& username) {
        const int PER_PAGE = 15;

        // count matching nodes in linked list
        int total = 0;
        for (TxRecord* t = head; t; t = t->next)
            if (username == "*" || t->username == username) total++;

        int pages = max(1, (total + PER_PAGE - 1) / PER_PAGE);
        int page  = 0;

        while (true) {
            cls();
            SetConsoleOutputCP(originalCP);
            DrawRectangle(28, 2, 95, 33, 7);
            SetConsoleOutputCP(CP_UTF8);
            gotoxy(52, 4); foreColor(3);
            if (username == "*") cout << u8"📜 ALL TRANSACTIONS";
            else cout << u8"📜 TRANSACTION HISTORY — " << username;
            SetConsoleOutputCP(originalCP);

            gotoxy(32, 7); foreColor(3);
            cout << left
                 << setw(14) << "USER"
                 << setw(22) << "TIMESTAMP"
                 << setw(16) << "TYPE"
                 << setw(12) << "AMOUNT"
                 << setw(14) << "BAL AFTER"
                 << "COUNTERPART";
            gotoxy(30, 8); foreColor(7); cout << string(88, char(196));

            // traverse linked list, skip to page offset
            int skip  = page * PER_PAGE;
            int shown = 0;
            int match = 0;
            int row   = 9;

            for (TxRecord* t = head; t && shown < PER_PAGE; t = t->next) {
                if (username != "*" && t->username != username) continue;
                match++;
                if (match <= skip) continue; // skip earlier pages
                shown++;
                int col = (t->type == "DEPOSIT" || t->type == "TRANSFER_IN") ? 2 : 4;
                gotoxy(32, row); foreColor(col);
                cout << left
                     << setw(14) << t->username
                     << setw(22) << t->timestamp
                     << setw(16) << t->type
                     << setw(12) << t->amount
                     << setw(14) << t->balanceAfter
                     << (t->counterpart.empty() ? "-" : t->counterpart);
                row++;
            }

            if (total == 0) { gotoxy(45, 12); foreColor(4); cout << "No transactions found."; }

            gotoxy(30, row+1); foreColor(7);
            cout << "Page " << (page+1) << "/" << pages << "  Total: " << total;
            gotoxy(30, row+2); foreColor(3);
            cout << "[\x1b[D\x1b[C] Navigate   [E] Export CSV   [ESC] Back";

            char k = getch();
            if (k == 27 || k == 13) break;
            if (k == 'e' || k == 'E') { exportCSV(username); }
            if (k == 0 || (unsigned char)k == 224) {
                k = getch();
                if (k == 77 && page < pages-1) page++;
                if (k == 75 && page > 0)       page--;
            }
        }
    }

    void exportCSV(const string& username) {
        string fname = (username == "*") ? "transactions_all.csv"
                                         : "transactions_" + username + ".csv";
        ofstream f(fname);
        f << "Username,Timestamp,Type,Amount,BalanceAfter,Counterpart\n";
        for (TxRecord* t = head; t; t = t->next) {
            if (username != "*" && t->username != username) continue;
            f << t->username << ","
              << t->timestamp << ","
              << t->type << ","
              << t->amount << ","
              << t->balanceAfter << ","
              << (t->counterpart.empty() ? "-" : t->counterpart) << "\n";
        }
        f.close();

        cls(); DrawRectangle(40,3,60,10,7);
        SetConsoleOutputCP(CP_UTF8);
        gotoxy(50, 7); foreColor(2); cout << u8"✅ Exported to: " << fname;
        SetConsoleOutputCP(originalCP);
        gotoxy(50, 10); foreColor(7); cout << "Press any key..."; getch();
    }

    void exportUsersCSV(void* userListPtr);

    void showAdminLog() {
        const int PER_PAGE = 15;

        // count nodes in linked list
        int total = 0;
        for (AdminRecord* r = adminHead; r; r = r->next) total++;

        int pages = max(1, (total + PER_PAGE - 1) / PER_PAGE);
        int page  = 0;

        while (true) {
            cls();
            SetConsoleOutputCP(originalCP);
            DrawRectangle(28, 2, 90, 33, 7);
            SetConsoleOutputCP(CP_UTF8);
            gotoxy(55, 4); foreColor(3); cout << u8"📋 ADMIN ACTIVITY LOG";
            SetConsoleOutputCP(originalCP);

            gotoxy(32, 7); foreColor(3);
            cout << left
                 << setw(22) << "TIMESTAMP"
                 << setw(16) << "ACTION"
                 << setw(16) << "TARGET"
                 << "DETAIL";
            gotoxy(30, 8); foreColor(7); cout << string(88, char(196));

            int skip  = page * PER_PAGE;
            int shown = 0;
            int idx   = 0;
            int row   = 9;

            for (AdminRecord* r = adminHead; r && shown < PER_PAGE; r = r->next) {
                idx++;
                if (idx <= skip) continue;
                shown++;
                gotoxy(32, row); foreColor(5);
                cout << left
                     << setw(22) << r->timestamp
                     << setw(16) << r->adminAction
                     << setw(16) << r->targetUser
                     << r->detail;
                row++;
            }

            if (total == 0) { gotoxy(45, 12); foreColor(4); cout << "No admin actions recorded."; }

            gotoxy(30, row+1); foreColor(7);
            cout << "Page " << (page+1) << "/" << pages << "  Total: " << total;
            gotoxy(30, row+2); cout << "[<- ->] Navigate   [ESC] Back";

            char k = getch();
            if (k == 27 || k == 13) break;
            if (k == 0 || (unsigned char)k == 224) {
                k = getch();
                if (k == 77 && page < pages-1) page++;
                if (k == 75 && page > 0)       page--;
            }
        }
    }
};

inline TransactionLog& getTxLog() {
    static TransactionLog instance;
    return instance;
}
#define txLog getTxLog()

#endif 

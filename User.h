#ifndef USER_H
#define USER_H

#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <algorithm>
using namespace std;

inline string hashPassword(const string& pw) {
    unsigned long h = 5381;
    for (char c : pw) h = ((h << 5) + h) + (unsigned char)c;
    char buf[17]; sprintf(buf, "%016lx", h);
    return string(buf);
}

inline bool isReservedUsername(const string& u) {
    // compare lowercase
    string low = u;
    for (char& c : low) c = tolower(c);
    return (low == "admin"  || low == "root"   ||
            low == "system" || low == "guest"  ||
            low == "rupp"   || low == "bank");
}

inline bool isValidUsername(const string& u) {
    if (u.empty() || u.length() < 3 || u.length() > 20) return false;
    // allow: a-z A-Z 0-9 _ and space
    for (char c : u)
        if (!isalnum(c) && c != '_' && c != ' ') return false;
    // no leading or trailing space
    if (u.front() == ' ' || u.back() == ' ') return false;
    // no double space
    for (int i = 0; i + 1 < (int)u.size(); i++)
        if (u[i] == ' ' && u[i+1] == ' ') return false;
    return true;
}

inline string normalizeUsername(const string& u) {
    string out = u;
    for (char& c : out) c = tolower((unsigned char)c);
    return out;
}

inline bool safeReadDouble(double& out) {
    if (!(cin >> out)) {
        cin.clear(); cin.ignore(10000, '\n'); return false;
    }
    cin.ignore(10000, '\n');
    return true;
}

inline double& globalInterestRate() {
    static double rate = 0.02;
    return rate;
}

inline int& nextAccountId() {
    static int id = 1000;
    return id;
}

struct UserNode {
    int    accountId;    
    string username;
    string passwordHash;
    string emoji;
    double balance;
    bool   isLocked;
    double dailyWithdrawn;
    double dailyTransferred;
    string lastWithdrawDate;
    string lastTransferDate;
    string createdDate;
    string lastLoginDate;
    string interestLastApplied;
    UserNode* next;

    UserNode()
        : accountId(0), username(" "), passwordHash(" "), emoji(" "), balance(0.0),
          isLocked(false), dailyWithdrawn(0.0), dailyTransferred(0.0),
          lastWithdrawDate(""), lastTransferDate(""),
          createdDate(""), lastLoginDate(""),
          interestLastApplied(""), next(nullptr) {}

    UserNode(string u, string ph, string e, double b = 0.0)
        : accountId(0), username(u), passwordHash(ph), emoji(e), balance(b),
          isLocked(false), dailyWithdrawn(0.0), dailyTransferred(0.0),
          lastWithdrawDate(""), lastTransferDate(""),
          createdDate(""), lastLoginDate(""),
          interestLastApplied(""), next(nullptr) {}
};

inline string todayStr() {
    time_t t = time(nullptr);
    char buf[16];
    strftime(buf, sizeof(buf), "%Y-%m-%d", localtime(&t));
    return string(buf);
}
// monthStr — return ខែបច្ចុប្បន្ន ជា "YYYY-MM"
inline string monthStr() {
    time_t t = time(nullptr);
    char buf[10];
    strftime(buf, sizeof(buf), "%Y-%m", localtime(&t));
    return string(buf);
}
// nowStr — return ថ្ងៃ+ពេលវេលា ជា "YYYY-MM-DD HH:MM:SS"
inline string nowStr() {
    time_t t = time(nullptr);
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&t));
    return string(buf);
}

class UserList {
private:
    UserNode* head;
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
        char buf[512]; buf[0] = '\0';
        ifs.read(buf, len);
        if (ifs.fail()) return false;
        buf[len] = '\0'; s = buf; return true;
    }

    void swapData(UserNode* a, UserNode* b) {
        swap(a->accountId,           b->accountId);
        swap(a->username,            b->username);
        swap(a->passwordHash,        b->passwordHash);
        swap(a->emoji,               b->emoji);
        swap(a->balance,             b->balance);
        swap(a->isLocked,            b->isLocked);
        swap(a->dailyWithdrawn,      b->dailyWithdrawn);
        swap(a->dailyTransferred,    b->dailyTransferred);
        swap(a->lastWithdrawDate,    b->lastWithdrawDate);
        swap(a->lastTransferDate,    b->lastTransferDate);
        swap(a->createdDate,         b->createdDate);
        swap(a->lastLoginDate,       b->lastLoginDate);
        swap(a->interestLastApplied, b->interestLastApplied);
    }

public:
    UserList() : head(nullptr), count(0) {}
    ~UserList() { clear(); }

    void addUser(const string& u, const string& plainPw, const string& e, double b = 0.0) {
        UserNode* node = new UserNode(u, hashPassword(plainPw), e, b);
        node->accountId           = ++nextAccountId(); // auto-increment, never reused
        node->createdDate         = nowStr();
        node->interestLastApplied = monthStr();
        if (!head) { head = node; }
        else { UserNode* tmp = head; while (tmp->next) tmp = tmp->next; tmp->next = node; }
        count++;
    }

    bool checkPassword(UserNode* u, const string& plain) {
        return u->passwordHash == hashPassword(plain);
    }
    // setPassword — ប្ដូរ password (hash មុន store)
    void setPassword(UserNode* u, const string& plain) {
        u->passwordHash = hashPassword(plain);
    }

    UserNode* findUser(const string& username) {
        for (UserNode* t = head; t; t = t->next)
            if (t->username == username) return t;
        return nullptr;
    }

    bool userExists(const string& username) { return findUser(username) != nullptr; }

    UserNode* findById(int id) {
        for (UserNode* t = head; t; t = t->next)
            if (t->accountId == id) return t;
        return nullptr;
    }

    UserNode* findByPassword(const string& plain) {
        string h = hashPassword(plain);
        for (UserNode* t = head; t; t = t->next)
            if (t->passwordHash == h) return t;
        return nullptr;
    }

    bool deleteUser(const string& username) {
        if (!head) return false;
        if (head->username == username) {
            UserNode* t = head; head = head->next; delete t; count--; return true;
        }
        for (UserNode* p = head; p->next; p = p->next) {
            if (p->next->username == username) {
                UserNode* t = p->next; p->next = t->next; delete t; count--; return true;
            }
        }
        return false;
    }

    void refreshDailyLimit(UserNode* u) {
        string today = todayStr();
        if (u->lastWithdrawDate != today) { u->dailyWithdrawn = 0.0; u->lastWithdrawDate = today; }
        if (u->lastTransferDate != today) { u->dailyTransferred = 0.0; u->lastTransferDate = today; }
    }

    void applyMonthlyInterest(UserNode* u) {
        string cur = monthStr();
        if (u->interestLastApplied == cur) return;
        if (!u->interestLastApplied.empty())
            u->balance += u->balance * globalInterestRate();
        u->interestLastApplied = cur;
    }
    void sortByUsername() {
        bool sw; do { sw = false;
            for (UserNode* c = head; c && c->next; c = c->next)
                if (c->username > c->next->username) { swapData(c,c->next); sw=true; }
        } while (sw);
    }
    void sortByBalanceDesc() {
        bool sw; do { sw = false;
            for (UserNode* c = head; c && c->next; c = c->next)
                if (c->balance < c->next->balance) { swapData(c,c->next); sw=true; }
        } while (sw);
    }
    void sortByBalanceAsc() {
        bool sw; do { sw = false;
            for (UserNode* c = head; c && c->next; c = c->next)
                if (c->balance > c->next->balance) { swapData(c,c->next); sw=true; }
        } while (sw);
    }

    int       getCount() const { return count; }
    UserNode* getHead()  const { return head;  }
    UserNode* getAt(int index) {
        int i = 0;
        for (UserNode* t = head; t; t = t->next, i++)
            if (i == index) return t;
        return nullptr;
    }

    void clear() {
        UserNode* c = head;
        while (c) { UserNode* n = c->next; delete c; c = n; }
        head = nullptr; count = 0;
    }

    void saveToFile(const string& filename) const {
        ofstream ofs(filename, ios::binary | ios::trunc);
        for (UserNode* t = head; t; t = t->next) {
            ofs.write((char*)&t->accountId,     sizeof(t->accountId));
            writeStr(ofs, t->username);
            writeStr(ofs, t->passwordHash);
            writeStr(ofs, t->emoji);
            ofs.write((char*)&t->balance,          sizeof(t->balance));
            ofs.write((char*)&t->isLocked,         sizeof(t->isLocked));
            ofs.write((char*)&t->dailyWithdrawn,   sizeof(t->dailyWithdrawn));
            ofs.write((char*)&t->dailyTransferred, sizeof(t->dailyTransferred));
            writeStr(ofs, t->lastWithdrawDate);
            writeStr(ofs, t->lastTransferDate);
            writeStr(ofs, t->createdDate);
            writeStr(ofs, t->lastLoginDate);
            writeStr(ofs, t->interestLastApplied);
        }
        double r = globalInterestRate();
        ofs.write((char*)&r, sizeof(r));
        // save counter so IDs never repeat after reload
        int ctr = nextAccountId();
        ofs.write((char*)&ctr, sizeof(ctr));
        ofs.close();
    }

    void loadFromFile(const string& filename) {
        clear();
        ifstream ifs(filename, ios::binary);
        if (!ifs) return;
        while (true) {
            string u,ph,e,lwd,ltd,cd,lld,ila;
            double b=0; bool lk=false; double dw=0,dt=0;
            int aid=0;
            ifs.read((char*)&aid, sizeof(aid)); if (ifs.fail()) break;
            if (!readStr(ifs,u))  break;
            if (!readStr(ifs,ph)) break;
            if (!readStr(ifs,e))  break;
            ifs.read((char*)&b,  sizeof(b));  if (ifs.fail()) break;
            ifs.read((char*)&lk, sizeof(lk)); if (ifs.fail()) break;
            ifs.read((char*)&dw, sizeof(dw)); if (ifs.fail()) break;
            ifs.read((char*)&dt, sizeof(dt)); if (ifs.fail()) { dt=0; ifs.clear(); }
            if (!readStr(ifs,lwd)) break;
            if (!readStr(ifs,ltd)) { ltd=""; }
            if (!readStr(ifs,cd))  break;
            if (!readStr(ifs,lld)) break;
            if (!readStr(ifs,ila)) break;

            UserNode* node = new UserNode(u,ph,e,b);
            node->accountId           = aid;
            node->isLocked            = lk;
            node->dailyWithdrawn      = dw;
            node->dailyTransferred    = dt;
            node->lastWithdrawDate    = lwd;
            node->lastTransferDate    = ltd;
            node->createdDate         = cd;
            node->lastLoginDate       = lld;
            node->interestLastApplied = ila;
            if (!head) head = node;
            else { UserNode* tmp=head; while(tmp->next) tmp=tmp->next; tmp->next=node; }
            count++;
        }
        double r = 0;
        ifs.read((char*)&r, sizeof(r));
        if (!ifs.fail() && r > 0 && r < 1.0) globalInterestRate() = r;
        // restore counter
        int ctr = 0;
        ifs.read((char*)&ctr, sizeof(ctr));
        if (!ifs.fail() && ctr >= 1000) nextAccountId() = ctr;
        ifs.close();
    }
};

#endif // USER_H

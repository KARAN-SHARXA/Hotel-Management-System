/*
=======================================================
   HOTEL MANAGEMENT SYSTEM - C++ OOP Project
=======================================================
   OOP Concepts Used:
   1.  Classes & Objects
   2.  Encapsulation
   3.  Abstraction      (pure virtual functions)
   4.  Inheritance      (single + multilevel)
   5.  Polymorphism     (virtual function override)
   6.  Operator Overload(<<  +  ==)
   7.  Friend Function
   8.  Static Members
   9.  Templates
   10. Exception Handling
   11. File Handling    (save/load guests, bookings, invoices)
=======================================================
*/

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>
#include <stdexcept>
using namespace std;

// ─────────────────────────────────────────────────
// UTILITY
// ─────────────────────────────────────────────────
void line(char c = '=', int n = 55) { cout << string(n, c) << "\n"; }
void header(const string& t)        { line(); cout << "  " << t << "\n"; line(); }

// ─────────────────────────────────────────────────
// CUSTOM EXCEPTIONS
// ─────────────────────────────────────────────────
class HotelException : public exception {
    string msg;
public:
    HotelException(const string& m) : msg(m) {}
    const char* what() const noexcept override { return msg.c_str(); }
};
class RoomUnavailable : public HotelException {
public: RoomUnavailable(int n) : HotelException("Room " + to_string(n) + " is not available!") {}
};
class GuestNotFound : public HotelException {
public: GuestNotFound(const string& id) : HotelException("Guest ID not found: " + id) {}
};
class InvalidInput : public HotelException {
public: InvalidInput(const string& m) : HotelException("Invalid input: " + m) {}
};

// ─────────────────────────────────────────────────
// ABSTRACT BASE: Person
// ─────────────────────────────────────────────────
class Person {
protected:
    string id, name, phone;
public:
    Person() {}
    Person(string i, string n, string p) : id(i), name(n), phone(p) {}
    virtual void   display()  const = 0;
    virtual string getRole()  const = 0;
    string getId()    const { return id;    }
    string getName()  const { return name;  }
    string getPhone() const { return phone; }
    bool operator==(const Person& o) const { return id == o.id; }
    virtual ~Person() {}
};

// ─────────────────────────────────────────────────
// INHERITANCE: Guest -> Person
// ─────────────────────────────────────────────────
class Guest : public Person {
    string address;
    int    stays;
public:
    Guest() : stays(0) {}
    Guest(string i, string n, string p, string a)
        : Person(i, n, p), address(a), stays(0) {}

    void display() const override {
        cout << left << setw(8) << id << setw(18) << name
             << setw(14) << phone << setw(15) << address
             << stays << " stay(s)\n";
    }
    string getRole()    const override { return "Guest";  }
    string getAddress() const          { return address;  }
    int    getStays()   const          { return stays;    }
    void   addStay()                   { stays++;         }

    void saveToFile(ofstream& f) const {
        f << id << "," << name << "," << phone << "," << address << "," << stays << "\n";
    }
    static Guest* loadFromLine(const string& ln) {
        stringstream ss(ln);
        string i, n, p, a, s;
        getline(ss, i, ','); getline(ss, n, ',');
        getline(ss, p, ','); getline(ss, a, ',');
        getline(ss, s, ',');
        Guest* g = new Guest(i, n, p, a);
        int cnt = stoi(s);
        for (int x = 0; x < cnt; x++) g->addStay();
        return g;
    }
};

// ─────────────────────────────────────────────────
// INHERITANCE: Staff -> Person
// ─────────────────────────────────────────────────
class Staff : public Person {
protected:
    string dept;
    double salary;
public:
    Staff() : salary(0) {}
    Staff(string i, string n, string p, string d, double s)
        : Person(i, n, p), dept(d), salary(s) {}
    void display() const override {
        cout << left << setw(8) << id << setw(18) << name
             << setw(16) << dept << "Rs." << salary << "\n";
    }
    string getRole() const override { return "Staff"; }
    virtual ~Staff() {}
};

// MULTILEVEL INHERITANCE: Manager -> Staff -> Person
class Manager : public Staff {
    int teamSize;
public:
    Manager() : teamSize(0) {}
    Manager(string i, string n, string p, string d, double s, int t)
        : Staff(i, n, p, d, s), teamSize(t) {}
    void display() const override {
        cout << left << setw(8) << id << setw(18) << name
             << setw(16) << ("Mgr-" + dept) << "Team:" << teamSize << "\n";
    }
    string getRole() const override { return "Manager"; }
};

// ─────────────────────────────────────────────────
// ABSTRACT BASE: Room
// ─────────────────────────────────────────────────
class Room {
protected:
    int    roomNo, floor;
    double rate;
    bool   occupied;
public:
    Room() : roomNo(0), floor(0), rate(0), occupied(false) {}
    Room(int r, int f, double rt) : roomNo(r), floor(f), rate(rt), occupied(false) {}
    virtual double calcCost(int days) const = 0;
    virtual string getType()          const = 0;
    virtual void   display()          const = 0;
    int    getRoomNo()   const { return roomNo;    }
    bool   isOccupied()  const { return occupied;  }
    bool   isAvailable() const { return !occupied; }
    void   setOccupied(bool v) { occupied = v;     }
    virtual ~Room() {}
};

// POLYMORPHISM
class StandardRoom : public Room {
public:
    StandardRoom(int r, int f) : Room(r, f, 1500) {}
    double calcCost(int d) const override { return d * rate; }
    string getType()       const override { return "Standard"; }
    void   display()       const override {
        cout << left << setw(6) << roomNo << setw(12) << "Standard"
             << setw(8) << floor << setw(14) << "Rs.1500/night"
             << (occupied ? "Occupied" : "Available") << "\n";
    }
};

class DeluxeRoom : public Room {
public:
    DeluxeRoom(int r, int f) : Room(r, f, 3000) {}
    double calcCost(int d) const override { return d * rate * 1.1; }
    string getType()       const override { return "Deluxe"; }
    void   display()       const override {
        cout << left << setw(6) << roomNo << setw(12) << "Deluxe"
             << setw(8) << floor << setw(14) << "Rs.3000/night"
             << (occupied ? "Occupied" : "Available") << "\n";
    }
};

class SuiteRoom : public Room {
public:
    SuiteRoom(int r, int f) : Room(r, f, 8000) {}
    double calcCost(int d) const override { return d * rate + 500 * d; }
    string getType()       const override { return "Suite"; }
    void   display()       const override {
        cout << left << setw(6) << roomNo << setw(12) << "Suite"
             << setw(8) << floor << setw(14) << "Rs.8000/night"
             << (occupied ? "Occupied" : "Available") << "\n";
    }
};

// ─────────────────────────────────────────────────
// OPERATOR OVERLOADING: Invoice
// ─────────────────────────────────────────────────
class Invoice {
    string invId, guestId, guestName, type;
    int    roomNo, days;
    double roomCharge, service, tax, total;
public:
    Invoice() : roomNo(0), days(0), roomCharge(0), service(0), tax(0), total(0) {}
    Invoice(string inv, string gi, string gn, int rn, string tp, int d, double rc)
        : invId(inv), guestId(gi), guestName(gn), type(tp),
          roomNo(rn), days(d), roomCharge(rc) {
        service = rc * 0.10;
        tax     = (rc + service) * 0.18;
        total   = rc + service + tax;
    }
    double getTotal()   const { return total;   }
    string getInvId()   const { return invId;   }
    string getGuestId() const { return guestId; }

    Invoice operator+(const Invoice& o) const {
        Invoice m;
        m.invId = invId + "+" + o.invId;
        m.guestId = guestId; m.guestName = guestName;
        m.roomNo = roomNo; m.type = type;
        m.days = days + o.days;
        m.roomCharge = roomCharge + o.roomCharge;
        m.service = service + o.service;
        m.tax = tax + o.tax;
        m.total = total + o.total;
        return m;
    }

    friend ostream& operator<<(ostream& os, const Invoice& inv) {
        line('-', 45);
        os << "            INVOICE\n";
        line('-', 45);
        os << left
           << setw(18) << "Invoice ID:" << inv.invId     << "\n"
           << setw(18) << "Guest:"      << inv.guestName << "\n"
           << setw(18) << "Room No:"    << inv.roomNo    << "\n"
           << setw(18) << "Room Type:"  << inv.type      << "\n"
           << setw(18) << "Days:"       << inv.days      << "\n";
        line('-', 45);
        os << right
           << setw(28) << "Room Charge:  Rs." << fixed << setprecision(2) << inv.roomCharge << "\n"
           << setw(28) << "Service(10%): Rs." << inv.service << "\n"
           << setw(28) << "GST(18%):     Rs." << inv.tax     << "\n";
        line('-', 45);
        os << setw(28) << "TOTAL:        Rs." << inv.total << "\n";
        line('-', 45);
        return os;
    }

    void saveToFile(ofstream& f) const {
        f << invId << "," << guestId << "," << guestName << ","
          << roomNo << "," << type << "," << days << ","
          << roomCharge << "," << total << "\n";
    }
};

// ─────────────────────────────────────────────────
// TEMPLATE: Generic Registry
// ─────────────────────────────────────────────────
template <typename T>
class Registry {
    vector<T*> items;
    string     label;
public:
    Registry(const string& l) : label(l) {}
    void       add(T* t)       { items.push_back(t); }
    int        count()   const { return (int)items.size(); }
    vector<T*>& all()          { return items; }
    T* find(const string& id) {
        for (T* t : items)
            if (t->getId() == id) return t;
        return nullptr;
    }
    void showAll() const {
        if (items.empty()) { cout << "  No records.\n"; return; }
        for (T* t : items) t->display();
    }
    ~Registry() { for (T* t : items) delete t; }
};

// ─────────────────────────────────────────────────
// BOOKING
// ─────────────────────────────────────────────────
class Booking {
    string bookId, guestId, type;
    int    roomNo, days;
    double cost;
    bool   active;
    static int counter;
public:
    Booking(string gi, int rn, int d, double c, string tp)
        : guestId(gi), roomNo(rn), days(d), cost(c), active(true), type(tp) {
        counter++;
        bookId = "BK" + to_string(1000 + counter);
    }
    string getBookId()  const { return bookId;  }
    string getGuestId() const { return guestId; }
    int    getRoomNo()  const { return roomNo;  }
    int    getDays()    const { return days;    }
    double getCost()    const { return cost;    }
    bool   isActive()   const { return active;  }
    string getType()    const { return type;    }
    void   checkout()         { active = false; }
    static int getTotal()     { return counter; }

    void display() const {
        cout << left << setw(10) << bookId << setw(10) << guestId
             << setw(7) << roomNo << setw(12) << type
             << setw(6) << days
             << setw(12) << (active ? "Active" : "Closed")
             << "Rs." << fixed << setprecision(2) << cost << "\n";
    }
    void saveToFile(ofstream& f) const {
        f << bookId << "," << guestId << "," << roomNo << ","
          << days << "," << cost << "," << (active ? 1 : 0) << "," << type << "\n";
    }
};
int Booking::counter = 0;

// ─────────────────────────────────────────────────
// HOTEL CLASS
// ─────────────────────────────────────────────────
class Hotel {
    string           hotelName;
    vector<Room*>    rooms;
    vector<Booking*> bookings;
    vector<Invoice>  invoices;
    static int       totalHotels;

    string newInvId() { return "INV" + to_string(100 + (int)invoices.size() + 1); }

public:
    Hotel(const string& n) : hotelName(n) {
        totalHotels++;
        for (int i = 101; i <= 104; i++) rooms.push_back(new StandardRoom(i, 1));
        for (int i = 201; i <= 203; i++) rooms.push_back(new DeluxeRoom(i, 2));
        rooms.push_back(new SuiteRoom(301, 3));
        rooms.push_back(new SuiteRoom(302, 3));
        cout << "[+] " << hotelName << " ready with " << rooms.size() << " rooms.\n";
    }

    Room* findRoom(int no) {
        for (Room* r : rooms)
            if (r->getRoomNo() == no) return r;
        return nullptr;
    }

    void showRooms(bool availOnly = false) {
        header(availOnly ? "AVAILABLE ROOMS" : "ALL ROOMS");
        cout << left << setw(6) << "Room" << setw(12) << "Type"
             << setw(8) << "Floor" << setw(14) << "Rate" << "Status\n";
        line('-', 52);
        for (Room* r : rooms)
            if (!availOnly || r->isAvailable())
                r->display();
    }

    void checkIn(Registry<Guest>& gr, const string& gid, int roomNo, int days) {
        Guest* g = gr.find(gid);
        if (!g)                throw GuestNotFound(gid);
        Room* r = findRoom(roomNo);
        if (!r)                throw HotelException("Room does not exist!");
        if (!r->isAvailable()) throw RoomUnavailable(roomNo);
        if (days <= 0)         throw InvalidInput("Days must be > 0");

        double cost = r->calcCost(days);
        Booking* b  = new Booking(gid, roomNo, days, cost, r->getType());
        r->setOccupied(true);
        bookings.push_back(b);
        g->addStay();

        cout << "\n[CHECK-IN SUCCESS]\n"
             << "  Guest   : " << g->getName() << "\n"
             << "  Room    : " << roomNo << " (" << r->getType() << ")\n"
             << "  Days    : " << days << "\n"
             << "  Cost    : Rs." << fixed << setprecision(2) << cost << "\n"
             << "  Booking : " << b->getBookId() << "\n";
    }

    void checkOut(Registry<Guest>& gr, const string& bookId) {
        Booking* found = nullptr;
        for (Booking* b : bookings)
            if (b->getBookId() == bookId && b->isActive()) { found = b; break; }
        if (!found) throw HotelException("Active booking not found: " + bookId);

        Room* r = findRoom(found->getRoomNo());
        if (r) r->setOccupied(false);
        found->checkout();

        Guest* g = gr.find(found->getGuestId());
        string gName = g ? g->getName() : "Unknown";

        Invoice inv(newInvId(), found->getGuestId(), gName,
                    found->getRoomNo(), found->getType(),
                    found->getDays(),  found->getCost());
        invoices.push_back(inv);
        cout << inv;
    }

    void showBookings() {
        header("ALL BOOKINGS");
        cout << left << setw(10) << "BookingID" << setw(10) << "GuestID"
             << setw(7) << "Room" << setw(12) << "Type"
             << setw(6) << "Days" << setw(12) << "Status" << "Amount\n";
        line('-', 65);
        if (bookings.empty()) { cout << "  No bookings yet.\n"; return; }
        for (Booking* b : bookings) b->display();
    }

    void showInvoices() {
        header("ALL INVOICES");
        if (invoices.empty()) { cout << "  No invoices yet.\n"; return; }
        for (const Invoice& inv : invoices) cout << inv;
    }

    void showSummary() {
        int occ = 0, avail = 0;
        for (Room* r : rooms) r->isOccupied() ? occ++ : avail++;
        double rev = 0;
        for (const Invoice& i : invoices) rev += i.getTotal();
        header("HOTEL SUMMARY");
        cout << left
             << setw(22) << "Hotel:"       << hotelName           << "\n"
             << setw(22) << "Total Rooms:" << rooms.size()        << "\n"
             << setw(22) << "Occupied:"    << occ                 << "\n"
             << setw(22) << "Available:"   << avail               << "\n"
             << setw(22) << "Bookings:"    << Booking::getTotal() << "\n"
             << setw(22) << "Revenue:"     << "Rs." << fixed << setprecision(2) << rev << "\n";
    }

    // ── FILE HANDLING ─────────────────────────────

    void saveGuests(Registry<Guest>& gr, const string& fname) {
        ofstream f(fname);
        if (!f) throw HotelException("Cannot write file: " + fname);
        for (Guest* g : gr.all()) g->saveToFile(f);
        cout << "[FILE] Saved " << gr.count() << " guests to " << fname << "\n";
    }

    void loadGuests(Registry<Guest>& gr, const string& fname) {
        ifstream f(fname);
        if (!f) { cout << "[FILE] No saved guest data found.\n"; return; }
        string ln;
        int count = 0;
        while (getline(f, ln))
            if (!ln.empty()) { gr.add(Guest::loadFromLine(ln)); count++; }
        cout << "[FILE] Loaded " << count << " guests from " << fname << "\n";
    }

    void saveBookings(const string& fname) {
        ofstream f(fname);
        if (!f) throw HotelException("Cannot write file: " + fname);
        for (Booking* b : bookings) b->saveToFile(f);
        cout << "[FILE] Saved " << bookings.size() << " bookings to " << fname << "\n";
    }

    void saveInvoices(const string& fname) {
        ofstream f(fname);
        if (!f) throw HotelException("Cannot write file: " + fname);
        for (const Invoice& inv : invoices) inv.saveToFile(f);
        cout << "[FILE] Saved " << invoices.size() << " invoices to " << fname << "\n";
    }

    void saveAll(Registry<Guest>& gr) {
        saveGuests(gr,    "guests.txt");
        saveBookings(     "bookings.txt");
        saveInvoices(     "invoices.txt");
        cout << "[FILE] All data saved successfully.\n";
    }

    void loadAll(Registry<Guest>& gr) {
        loadGuests(gr, "guests.txt");
    }

    friend void showStats(const Hotel& h);
    static int getHotelCount() { return totalHotels; }

    ~Hotel() {
        for (Room*    r : rooms)    delete r;
        for (Booking* b : bookings) delete b;
    }
};
int Hotel::totalHotels = 0;

// FRIEND FUNCTION
void showStats(const Hotel& h) {
    cout << "\n[FRIEND FUNCTION - Internal Stats]\n"
         << "  Rooms    : " << h.rooms.size()    << "\n"
         << "  Bookings : " << h.bookings.size() << "\n"
         << "  Invoices : " << h.invoices.size() << "\n";
}

// ─────────────────────────────────────────────────
// MENU + MAIN
// ─────────────────────────────────────────────────
void menu() {
    cout << "\n";
    line('=', 42);
    cout << "     HOTEL MANAGEMENT SYSTEM\n";
    line('=', 42);
    cout << "  1.  Show all rooms\n"
         << "  2.  Show available rooms\n"
         << "  3.  Add guest\n"
         << "  4.  Show all guests\n"
         << "  5.  Check-in\n"
         << "  6.  Check-out\n"
         << "  7.  Show bookings\n"
         << "  8.  Show invoices\n"
         << "  9.  Hotel summary\n"
         << "  10. Save all data to files\n"
         << "  11. Internal stats (friend fn)\n"
         << "  0.  Exit\n";
    line('-', 42);
    cout << "  Choice: ";
}

int main() {
    Hotel           hotel("Grand Plaza, Ludhiana");
    Registry<Guest> guests("GUESTS");
    Registry<Staff> staff("STAFF");

    // Load guests from file (File Handling)
    hotel.loadAll(guests);

    // Default staff
    staff.add(new Staff  ("S01", "Suresh Patel", "9800000001", "Reception", 35000));
    staff.add(new Manager("M01", "Vikram Singh", "9800000002", "Ops", 60000,  8));

    // Add default guests only if file was empty
    if (guests.count() == 0) {
        guests.add(new Guest("G01", "Rajesh Kumar", "9876543210", "Delhi"));
        guests.add(new Guest("G02", "Priya Sharma", "9812345678", "Mumbai"));
        guests.add(new Guest("G03", "Amit Verma",   "9871234560", "Chennai"));
    }

    int ch;
    do {
        menu();
        cin >> ch;
        cin.ignore();

        try {
            switch (ch) {
            case 1:  hotel.showRooms(false); break;
            case 2:  hotel.showRooms(true);  break;

            case 3: {
                string i, n, p, a;
                cout << "Guest ID : "; getline(cin, i);
                cout << "Name     : "; getline(cin, n);
                cout << "Phone    : "; getline(cin, p);
                cout << "Address  : "; getline(cin, a);
                guests.add(new Guest(i, n, p, a));
                cout << "[+] Guest added: " << n << "\n";
                break;
            }

            case 4:
                header("GUEST LIST");
                cout << left << setw(8) << "ID" << setw(18) << "Name"
                     << setw(14) << "Phone" << setw(15) << "Address" << "Stays\n";
                line('-', 60);
                guests.showAll();
                break;

            case 5: {
                string gid; int rno, days;
                cout << "Guest ID  : "; getline(cin, gid);
                cout << "Room No   : "; cin >> rno;
                cout << "No. Days  : "; cin >> days;
                cin.ignore();
                hotel.checkIn(guests, gid, rno, days);
                break;
            }

            case 6: {
                string bid;
                cout << "Booking ID: "; getline(cin, bid);
                hotel.checkOut(guests, bid);
                break;
            }

            case 7:  hotel.showBookings(); break;
            case 8:  hotel.showInvoices(); break;
            case 9:  hotel.showSummary();  break;
            case 10: hotel.saveAll(guests); break;

            case 11:
                showStats(hotel);
                cout << "  Hotels created : " << Hotel::getHotelCount() << "\n"
                     << "  Total bookings : " << Booking::getTotal()    << "\n";
                break;

            case 0:
                hotel.saveAll(guests);
                cout << "\nGoodbye! All data saved.\n";
                line();
                break;

            default:
                cout << "[!] Invalid choice. Try again.\n";
            }

        } catch (HotelException& e) {
            cout << "\n[ERROR] " << e.what() << "\n";
        } catch (exception& e) {
            cout << "\n[SYSTEM ERROR] " << e.what() << "\n";
        }

    } while (ch != 0);

    return 0;
}
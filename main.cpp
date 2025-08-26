#include <bits/stdc++.h>
using namespace std;

struct Passenger {
    string name;
    int age;
};

class Train {
public:
    int trainNo;
    string trainName, source, destination;
    int totalSeats, availableSeats;
    double fare;
    string departureTime;

    Train() {}
    Train(int no, string name, string src, string dest, int seats, double fareAmt, string dep) {
        trainNo = no;
        trainName = name;
        source = src;
        destination = dest;
        totalSeats = seats;
        availableSeats = seats;
        fare = fareAmt;
        departureTime = dep;
    }

    void displayTrain() const {
        cout << "Train No: " << trainNo << " | " << trainName 
             << " | " << source << "->" << destination
             << " | Fare: " << fare << " | Seats: " << availableSeats
             << " | Dep: " << departureTime << "\n";
    }
};

class Reservation {
public:
    int pnr;
    vector<Passenger> passengers;
    int trainNo;
    int seatsBooked;
    double totalFare;
    string travelDate;

    void displayTicket() const {
        cout << "\n--- Ticket Details ---\n";
        cout << "PNR: " << pnr << "\nTrain No: " << trainNo 
             << "\nTravel Date: " << travelDate << "\nSeats: " << seatsBooked 
             << "\nTotal Fare: " << totalFare << "\nPassengers:\n";
        for (auto &p : passengers)
            cout << "  " << p.name << " (" << p.age << ")\n";
    }
};

vector<Train> trains;
vector<Reservation> reservations;
int pnrCounter = 1000;

void saveTrains() {
    ofstream out("trains.txt");
    for (auto &t : trains) {
        out << t.trainNo << "," << t.trainName << "," << t.source << "," << t.destination
            << "," << t.totalSeats << "," << t.availableSeats << "," << t.fare << "," << t.departureTime << "\n";
    }
}

void loadTrains() {
    ifstream in("trains.txt");
    if (!in) return;
    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        Train t; char c;
        ss >> t.trainNo >> c;
        getline(ss, t.trainName, ',');
        getline(ss, t.source, ',');
        getline(ss, t.destination, ',');
        ss >> t.totalSeats >> c >> t.availableSeats >> c >> t.fare >> c;
        getline(ss, t.departureTime);
        trains.push_back(t);
    }
}

void saveReservations() {
    ofstream out("reservations.txt");
    for (auto &r : reservations) {
        out << r.pnr << "," << r.trainNo << "," << r.seatsBooked << "," 
            << r.totalFare << "," << r.travelDate << ",";
        for (size_t i = 0; i < r.passengers.size(); i++) {
            out << r.passengers[i].name << ":" << r.passengers[i].age;
            if (i < r.passengers.size()-1) out << "|";
        }
        out << "\n";
    }
}

void loadReservations() {
    ifstream in("reservations.txt");
    if (!in) return;
    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        Reservation r; char c;
        string passengersStr;
        ss >> r.pnr >> c >> r.trainNo >> c >> r.seatsBooked >> c >> r.totalFare >> c;
        getline(ss, r.travelDate, ',');
        getline(ss, passengersStr);
        stringstream pss(passengersStr);
        string token;
        while (getline(pss, token, '|')) {
            size_t pos = token.find(':');
            Passenger p{token.substr(0, pos), stoi(token.substr(pos+1))};
            r.passengers.push_back(p);
        }
        reservations.push_back(r);
    }
}

Train* findTrain(int no) {
    for (auto &t : trains) if (t.trainNo == no) return &t;
    return nullptr;
}

void viewTrains() {
    cout << "\n--- Available Trains ---\n";
    for (auto &t : trains) t.displayTrain();
}

void bookTicket() {
    int no;
    cout << "\nEnter Train Number: ";
    cin >> no;
    Train* tr = findTrain(no);
    if (!tr) { cout << "Train not found!\n"; return; }

    int n; cout << "Enter number of passengers: ";
    cin >> n;
    if (n > tr->availableSeats) { cout << "Not enough seats!\n"; return; }

    vector<Passenger> ps(n);
    for (int i = 0; i < n; i++) {
        cout << "Name of passenger " << i+1 << ": "; cin >> ps[i].name;
        cout << "Age: "; cin >> ps[i].age;
    }
    string date; 
    cout << "Enter travel date (DD-MM-YYYY): ";
    cin >> date;

    Reservation r;
    r.pnr = pnrCounter++;
    r.passengers = ps;
    r.trainNo = no;
    r.seatsBooked = n;
    r.travelDate = date;
    r.totalFare = n * tr->fare;
    tr->availableSeats -= n;
    reservations.push_back(r);
    saveReservations();
    saveTrains();

    cout << "\nBooking successful!\n";
    r.displayTicket();

    // Save ticket file
    string filename = "ticket_" + to_string(r.pnr) + ".txt";
    ofstream ticket(filename);
    ticket << "PNR: " << r.pnr << "\nTrain No: " << r.trainNo << "\nTravel Date: " << r.travelDate << "\n";
    for (auto &p : ps) ticket << p.name << " (" << p.age << ")\n";
    ticket.close();
}

void cancelTicket() {
    int pnr; cout << "Enter PNR: "; cin >> pnr;
    for (auto it = reservations.begin(); it != reservations.end(); ++it) {
        if (it->pnr == pnr) {
            Train* tr = findTrain(it->trainNo);
            if (tr) tr->availableSeats += it->seatsBooked;
            reservations.erase(it);
            saveReservations(); saveTrains();
            cout << "Ticket cancelled!\n"; return;
        }
    }
    cout << "PNR not found.\n";
}

void searchPNR() {
    int pnr; cout << "Enter PNR: "; cin >> pnr;
    for (auto &r : reservations) if (r.pnr == pnr) { r.displayTicket(); return; }
    cout << "PNR not found!\n";
}

void adminMenu() {
    string pass; 
    cout << "Enter admin password: "; cin >> pass;
    if (pass != "admin123") { cout << "Wrong password!\n"; return; }

    int ch;
    do {
        cout << "\n--- Admin Menu ---\n1. Add Train\n2. View All Trains\n3. View All Reservations\n4. Logout\nChoice: ";
        cin >> ch;
        if (ch == 1) {
            int no, seats; double fare; string name, src, dest, dep;
            cout << "Train No: "; cin >> no;
            cout << "Name: "; cin >> name;
            cout << "Source: "; cin >> src;
            cout << "Destination: "; cin >> dest;
            cout << "Total Seats: "; cin >> seats;
            cout << "Fare per seat: "; cin >> fare;
            cout << "Departure Time: "; cin >> dep;
            trains.push_back(Train(no, name, src, dest, seats, fare, dep));
            saveTrains();
        } else if (ch == 2) viewTrains();
        else if (ch == 3) for (auto &r : reservations) r.displayTicket();
    } while (ch != 4);
}

void mainMenu() {
    int ch;
    do {
        cout << "\n--- Railway Reservation System ---\n";
        cout << "1. View Trains\n2. Book Ticket\n3. Cancel Ticket\n4. Search PNR\n5. Admin Login\n6. Exit\n";
        cout << "Enter choice: ";
        cin >> ch;
        switch (ch) {
            case 1: viewTrains(); break;
            case 2: bookTicket(); break;
            case 3: cancelTicket(); break;
            case 4: searchPNR(); break;
            case 5: adminMenu(); break;
            case 6: cout << "Goodbye!\n"; break;
            default: cout << "Invalid!\n";
        }
    } while (ch != 6);
}

int main() {
    loadTrains();
    loadReservations();
    mainMenu();
    return 0;
}

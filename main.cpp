#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
using namespace std;

class Train {
public:
    int trainNo;
    string name, source, destination;
    int seats;

    Train(int t=0, string n="", string s="", string d="", int seat=0) {
        trainNo = t; name = n; source = s; destination = d; seats = seat;
    }

    void display() {
        cout << trainNo << " | " << name << " | " << source << " -> " << destination
             << " | Seats: " << seats << endl;
    }
};

class Ticket {
public:
    int ticketID;
    string passenger;
    int trainNo;
    int seatsBooked;

    Ticket(int id=0, string pass="", int tn=0, int sb=0) {
        ticketID = id; passenger = pass; trainNo = tn; seatsBooked = sb;
    }

    void display() {
        cout << "TicketID: " << ticketID << " | Passenger: " << passenger
             << " | Train: " << trainNo << " | Seats: " << seatsBooked << endl;
    }
};

class ReservationSystem {
    vector<Train> trains;
    vector<Ticket> tickets;
    int nextTicketID = 5001;

public:
    ReservationSystem() { loadData(); }

    void addTrain() {
        int no, seat;
        string n, s, d;
        cout << "Enter Train No: "; cin >> no;
        cout << "Enter Name: "; cin.ignore(); getline(cin, n);
        cout << "Enter Source: "; getline(cin, s);
        cout << "Enter Destination: "; getline(cin, d);
        cout << "Enter Seats: "; cin >> seat;
        trains.push_back(Train(no,n,s,d,seat));
        cout << "Train Added Successfully!\n";
    }

    void showTrains() {
        cout << "\n--- Available Trains ---\n";
        if(trains.empty()) {
            cout << "No trains available.\n";
            return;
        }
        for (auto &t : trains) t.display();
    }

    void bookTicket() {
        int tn, seatReq;
        string pname;
        cout << "Enter Train No: "; cin >> tn;
        cout << "Enter Passenger Name: "; cin.ignore(); getline(cin, pname);
        cout << "Seats Required: "; cin >> seatReq;

        for (auto &t : trains) {
            if (t.trainNo == tn) {
                if (t.seats >= seatReq) {
                    t.seats -= seatReq;
                    tickets.push_back(Ticket(nextTicketID++, pname, tn, seatReq));
                    cout << "Booking Confirmed! TicketID: " << nextTicketID-1 << endl;
                    return;
                } else {
                    cout << "Not enough seats!\n";
                    return;
                }
            }
        }
        cout << "Train Not Found!\n";
    }

    void showTickets() {
        cout << "\n--- Booked Tickets ---\n";
        if(tickets.empty()) {
            cout << "No tickets booked.\n";
            return;
        }
        for (auto &tk : tickets) tk.display();
    }

    void cancelTicket() {
        int id;
        cout << "Enter TicketID to cancel: "; cin >> id;
        for (int i=0; i<tickets.size(); i++) {
            if (tickets[i].ticketID == id) {
                for (auto &t : trains) {
                    if (t.trainNo == tickets[i].trainNo) {
                        t.seats += tickets[i].seatsBooked;
                        break;
                    }
                }
                tickets.erase(tickets.begin()+i);
                cout << "Ticket Cancelled Successfully!\n";
                return;
            }
        }
        cout << "TicketID Not Found!\n";
    }

    void saveData() {
        ofstream trainFile("sample1.txt");
        for (auto &t : trains)
            trainFile << t.trainNo << "," << t.name << "," << t.source << ","
                      << t.destination << "," << t.seats << "\n";
        trainFile.close();

        ofstream ticketFile("sample2.txt");
        for (auto &tk : tickets)
            ticketFile << tk.ticketID << "," << tk.passenger << "," << tk.trainNo
                       << "," << tk.seatsBooked << "\n";
        ticketFile.close();
    }

    void loadData() {
        // Load trains safely
        ifstream trainFile("sample1.txt");
        if (trainFile) {
            trains.clear();
            string line;
            while (getline(trainFile, line)) {
                if(line.empty()) continue; // skip empty lines
                stringstream ss(line);
                string n,s,d,temp;
                int no, seat;
                try {
                    if(!getline(ss, temp, ',')) continue;
                    no = stoi(temp);
                    if(!getline(ss, n, ',')) continue;
                    if(!getline(ss, s, ',')) continue;
                    if(!getline(ss, d, ',')) continue;
                    if(!getline(ss, temp, ',')) continue;
                    seat = stoi(temp);
                    trains.push_back(Train(no,n,s,d,seat));
                } catch(...) {
                    cout << "Skipping invalid train line: " << line << endl;
                    continue;
                }
            }
        }
        trainFile.close();

        // Load tickets safely
        ifstream ticketFile("sample2.txt");
        if (ticketFile) {
            tickets.clear();
            string line;
            while (getline(ticketFile, line)) {
                if(line.empty()) continue; // skip empty lines
                stringstream ss(line);
                string pname,temp;
                int id, tn, sb;
                try {
                    if(!getline(ss, temp, ',')) continue;
                    id = stoi(temp);
                    if(!getline(ss, pname, ',')) continue;
                    if(!getline(ss, temp, ',')) continue;
                    tn = stoi(temp);
                    if(!getline(ss, temp, ',')) continue;
                    sb = stoi(temp);
                    tickets.push_back(Ticket(id,pname,tn,sb));
                    if(id >= nextTicketID) nextTicketID = id+1;
                } catch(...) {
                    cout << "Skipping invalid ticket line: " << line << endl;
                    continue;
                }
            }
        }
        ticketFile.close();
    }

    ~ReservationSystem() { saveData(); }
};

int main() {
    ReservationSystem rs;
    int choice;
    do {
        cout << "\n--- Railway Reservation Menu ---\n";
        cout << "1. Add Train\n2. Show Trains\n3. Book Ticket\n";
        cout << "4. Show Tickets\n5. Cancel Ticket\n6. Exit\nChoice: ";
        cin >> choice;
        switch(choice) {
            case 1: rs.addTrain(); break;
            case 2: rs.showTrains(); break;
            case 3: rs.bookTicket(); break;
            case 4: rs.showTickets(); break;
            case 5: rs.cancelTicket(); break;
            case 6: cout << "Exiting...\n"; break;
            default: cout << "Invalid Choice!\n";
        }
    } while(choice != 6);
    return 0;
}

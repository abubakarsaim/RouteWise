#include "Console.h"
#include <iostream>
#include <sstream>

using namespace std;

namespace {
string trim(const string& line) {
    size_t start = line.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    return line.substr(start, line.find_last_not_of(" \t\r\n") - start + 1);
}

bool integer(const string& line, int& value) {
    istringstream stream(line);
    char extra;
    return (stream >> value) && !(stream >> extra);
}

class Fields {
    istream& input;
    ostream& out;
    bool interactive;
    bool valid = true;
public:
    Fields(istream& in, ostream& output, bool terminal)
        : input(in), out(output), interactive(terminal) {}
    string line(const char* prompt) {
        if (interactive) out << prompt << ": " << flush;
        string value;
        if (!getline(input, value)) valid = false;
        return trim(value);
    }
    int number(const char* prompt) {
        int result = 0;
        if (!integer(line(prompt), result)) valid = false;
        return result;
    }
    double weight() {
        istringstream stream(line("Weight in kg"));
        double result = 0;
        char extra;
        if (!(stream >> result) || (stream >> extra)) valid = false;
        return result;
    }
    bool ready() {
        if (!valid) out << "Invalid number or incomplete input. Operation cancelled.\n";
        return valid;
    }
};

void menu(ostream& out) {
    out << "\nROUTEWISE DELIVERY SYSTEM\n"
        << " 1  Register customer           12  BFS and reachability\n"
        << " 2  Register parcel             13  DFS and reachability\n"
        << " 3  Track parcel by hash        14  Find shortest route\n"
        << " 4  Add normal request          15  Minimum delivery network\n"
        << " 5  Add urgent request          16  Compare BST and AVL\n"
        << " 6  Process next delivery       17  System statistics\n"
        << " 7  Mark delivered              18  Exit\n"
        << " 8  Undo last change            19  Add location\n"
        << " 9  Pending deliveries          20  Add road\n"
        << "10  Parcel records              21  Delivery history\n"
        << "11  Display both network views  22  Search both trees\n"
        << " 0  Show menu                   23  Find route for a parcel\n";
}

bool setupCommand(int choice, RouteWise& app, Fields& fields, ostream& out) {
    if (choice == 1) {
        int id = fields.number("Customer ID");
        string name = fields.line("Name");
        string phone = fields.line("Phone");
        string address = fields.line("Address");
        return fields.ready() && app.registerCustomer(id, name, phone, address, out);
    }
    if (choice == 2) {
        int id = fields.number("Tracking ID");
        int customer = fields.number("Customer ID");
        string from = fields.line("Source location");
        string to = fields.line("Destination location");
        double kg = fields.weight();
        int priority = fields.number("Priority (0 normal, 1-5 urgent)");
        return fields.ready() && app.registerParcel(id, customer, from, to, kg, priority, out);
    }
    RoadNetwork& city = app.network();
    if (choice == 19) {
        string name = fields.line("Location name");
        if (!fields.ready()) return false;
        bool added = city.addLocation(name);
        out << (added ? "Location added." : "Empty or duplicate location.") << '\n';
        return added;
    }
    int from = city.indexOf(fields.line("First location"));
    int to = city.indexOf(fields.line("Second location"));
    int km = fields.number("Distance in whole km");
    if (!fields.ready()) return false;
    bool added = city.addRoad(from, to, km);
    out << (added ? "Road added." : "Invalid road: check endpoints, positive distance and duplicates.") << '\n';
    return added;
}

bool isSetup(int choice) { return choice == 1 || choice == 2 || choice == 19 || choice == 20; }
}

bool loadData(RouteWise& app, istream& input, ostream& out) {
    string line;
    int record = 0;
    while (getline(input, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        ++record;
        int choice;
        Fields fields(input, out, false);
        if (!integer(line, choice) || !isSetup(choice) || !setupCommand(choice, app, fields, out)) {
            out << "Sample load stopped at record " << record << ".\n";
            return false;
        }
    }
    out << "Loaded " << record << " setup records.\n";
    return true;
}

void runConsole(RouteWise& app, istream& input, ostream& out) {
    menu(out);
    RoadNetwork& city = app.network();
    string line;
    while (true) {
        out << "\nRouteWise [0 = menu] > " << flush;
        if (!getline(input, line)) break;
        int choice;
        if (!integer(trim(line), choice) || choice < 0 || choice > 23) {
            out << "Enter a menu number from 0 to 23.\n";
            continue;
        }
        if (choice == 18) return;
        Fields fields(input, out, true);
        if (isSetup(choice)) {
            setupCommand(choice, app, fields, out);
            continue;
        }
        int id;
        switch (choice) {
            case 0: menu(out); break;
            case 3: case 4: case 5: case 7: case 22: case 23:
                id = fields.number("Tracking ID");
                if (!fields.ready()) break;
                if (choice == 3) app.track(id, out);
                else if (choice == 7) app.deliver(id, out);
                else if (choice == 22) app.treeSearch(id, out);
                else if (choice == 23) app.parcelRoute(id, out);
                else app.schedule(id, choice == 5, out);
                break;
            case 6: app.dispatch(out); break;
            case 8: app.undo(out); break;
            case 9: app.pending(out); break;
            case 10: app.parcels(out); break;
            case 11: city.display(out); break;
            case 12: case 13: case 14: {
                int from = city.indexOf(fields.line("Source location"));
                int to = city.indexOf(fields.line("Destination location"));
                if (!fields.ready()) break;
                if (choice == 14) city.shortestRoute(from, to, out);
                else city.traverse(from, to, choice == 13, out);
                break;
            }
            case 15: city.minimumNetwork(out); break;
            case 16: app.compare(out); break;
            case 17: app.statistics(out); break;
            case 21: app.history(out); break;
        }
    }
    out << '\n';
}

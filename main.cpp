#include "src/Console.h"
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    RouteWise app;
    if (argc > 1) {
        if (string(argv[1]) != "--demo" || argc > 3) {
            cerr << "Usage: routewise [--demo [data-file]]" << endl;
            return 1;
        }
        const char* path = argc == 3 ? argv[2] : "data/demo.txt";
        ifstream input(path);
        if (!input) {
            cerr << "Cannot open " << path << endl;
            return 1;
        }
        if (!loadData(app, input, cout)) return 1;
    }
    runConsole(app, cin, cout);
    return 0;
}

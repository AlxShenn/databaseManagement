#include "include/hashTable.h"
#include "include/queue.h"
#include "include/set.h"
#include "include/stack.h"
#include "storage.h"
#include <iostream>

using namespace std;

int main(int argc, char* argv[]) {
    string filename = "database.txt";
    string request = "";

    for (int i = 1; i < argc; ++i) {
        string argument = argv[i];
        if (argument == "--file" && i+1 < argc) filename = argv[++i];
        else if (argument == "--query" && i+1 < argc) request = argv[++i];
    }

    loadFromFile(filename);

    if (!(request.empty())) {
        requestProcessing(request);
    } else {
        cout << "Syntax: ./dbms --file <file> --query '<cmd> <name> [arguments]'" << endl;
    }

    saveToFile(filename);

    return 0;
}
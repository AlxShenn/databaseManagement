#include "storage.h"
#include <sstream>
#include <fstream>

using namespace std;

const int MAXNAMED = 10;
const int MAXELEMENTS = 100;

string stackNames[MAXNAMED]; Stack<string>* stacks[MAXNAMED]; int stackCount = 0;
string queueNames[MAXNAMED]; Queue<string>* queues[MAXNAMED]; int queueCount = 0;
string hashNames[MAXNAMED]; HashTable* hashes[MAXNAMED]; int hashCount = 0;
string setNames[MAXNAMED]; Set* sets[MAXNAMED]; int setCount = 0;

CommandType getCommand(const string& str) {
    if (str == "SADD") return CommandType::SADD;
    if (str == "SREM") return CommandType::SREM;
    if (str == "SISMEMBER") return CommandType::SISMEMBER;

    if (str == "SPUSH") return CommandType::SPUSH;
    if (str == "SPOP") return CommandType::SPOP;

    if (str == "QPUSH") return CommandType::QPUSH;
    if (str == "QPOP") return CommandType::QPOP;

    if (str == "HSET") return CommandType::HSET;
    if (str == "HDEL") return CommandType::HDEL;
    if (str == "HGET") return CommandType::HGET;
    return CommandType::UNKNOWN;
}

template <typename T>
T* getContainer(const string& name, T** containers, string* names, int& count) {
    for (int i = 0; i < count; ++i) {
        if (names[i] == name) return containers[i];
    }

    if (count >= MAXNAMED) {
        throw out_of_range("Reached maximum number of containers!\n");
    }
    containers[count] = new T;
    names[count] = name;
    return containers[count++];
}

void requestProcessing(const string& request) {
    istringstream input(request);
    string commandName, containerName;

    if (!(input >> commandName)) return;

    CommandType cmd = getCommand(commandName);
    if (cmd == CommandType::UNKNOWN) {
        cout << "Unknown command!\n";
        return;
    }

    if (!(input >> containerName)) {
        cout << "Got no container name!!\n";
        return;
    }

    switch (cmd) {
        case CommandType::SADD: {
            Set* targetSet = getContainer(containerName, sets, setNames, setCount);
            string element;
            if (targetSet && input >> element) {
                targetSet->add(element);
                cout << "-> " << element << endl;
            } else {
                cout << "No element to add!" << endl;
            }
            break;
        }
        case CommandType::SREM: {
            Set* targetSet = getContainer(containerName, sets, setNames, setCount);
            string element;
            if (targetSet && input >> element) {
                try {
                    targetSet->remove(element);
                    cout << "-> " << element << endl;
                } catch (...) {
                    cout << "Couldn't find the element!" << endl;
                }
            } else {
                cout << "No element to remove!" << endl;
            }
            break;
        }
        case CommandType::SISMEMBER: {
            Set* targetSet = getContainer(containerName, sets, setNames, setCount);
            string element;
            if (targetSet && input >> element) {
                try {
                    targetSet->contains(element);
                    cout << "TRUE" << endl;
                } catch (...) {
                    cout << "FALSE" << endl;
                }
            } else {
                cout << "No element to check!" << endl;
            }
            break;
        }

        case CommandType::SPUSH: {
            string itemToPush;
            Stack<string>* targetStack = getContainer(containerName, stacks, stackNames, stackCount);

            if (targetStack && input >> itemToPush) {
                targetStack->stackPush(itemToPush);
                cout << "-> " << itemToPush << endl;
            } else {
                cout << "No item to push!" << endl;
            }
            break;
        }
        case CommandType::SPOP: {
            Stack<string>* targetStack = getContainer(containerName, stacks, stackNames, stackCount);
            if (targetStack) {
                string itemToPop;
                try {
                    targetStack->stackPop(itemToPop);
                    cout << "-> " << itemToPop << endl;
                } catch (...) {
                    cout << "No element to remove!" << endl;
                }
            }
            break;
        }

        case CommandType::QPUSH: {
            Queue<string>* targetQueue = getContainer(containerName, queues, queueNames, queueCount);
            string itemToPush;
            if (targetQueue && input >> itemToPush) {
                targetQueue->push(itemToPush);
                cout << "-> " << itemToPush << endl;
            } else {
                cout << "No item to push!" << endl;
            }
            break;
        }
        case CommandType::QPOP: {
            Queue<string>* targetQueue = getContainer(containerName, queues, queueNames, queueCount);
            if (targetQueue) {
                string itemToPop;
                try {
                    targetQueue->pop(itemToPop);
                    cout << "-> " << itemToPop << endl;
                } catch (...) {
                    cout << "No element to remove!" << endl;
                }
            }
            break;
        }

        case CommandType::HSET: {
            HashTable* targetHash = getContainer(containerName, hashes, hashNames, hashCount);
            string hashKey, hashValue;
            if (targetHash && input >> hashKey >> hashValue) {
                targetHash->insert(hashKey, hashValue);
                cout << "-> " << hashKey << endl;
            } else {
                cout << "Got no key or value!" << endl;
            }
            break;
        }
        case CommandType::HDEL: {
            HashTable* targetHash = getContainer(containerName, hashes, hashNames, hashCount);
            string hashKey;
            if (targetHash && input >> hashKey) {
                try {
                    targetHash->remove(hashKey);
                    cout << "-> " << hashKey << endl;
                } catch (...) {
                    cout << "Couldn't find the key!" << endl;
                }
            } else {
                cout << "Got no key!!" << endl;
            }
            break;
        }
        case CommandType::HGET: {
            HashTable* targetHash = getContainer(containerName, hashes, hashNames, hashCount);
            string hashKey;
            if (targetHash && input >> hashKey) {
                try {
                    cout << "-> " << targetHash->get(hashKey) << endl;
                } catch (...) {
                    cout << "Couldn't find the key!" << endl;
                }
            } else {
                cout << "Got no key!\n";
            }
            break;
        }

        default:
            cout << "Unknown command" << endl;
            break;
    }
}

template <typename T>
void getContainers(ofstream& file, const string& typeOfContainer, T** containers, const string* names, int count) {
    for (int i = 0; i < count; ++i) {
        if (containers[i]->getSize() > 0) {
            file << typeOfContainer << " " << names[i] << " " << containers[i]->getSize() << " ";
            containers[i]->serialize(file);
            file << "\n";
        }
    }
}

void saveToFile(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) return;

    getContainers(file, "SET", sets,setNames, setCount);
    getContainers(file, "STACK",stacks, stackNames, stackCount);
    getContainers(file, "QUEUE", queues, queueNames, queueCount);
    getContainers(file, "HASH", hashes, hashNames, hashCount);
}

void loadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) return;

    string typeOfContainer, name;
    int count;

    while (file >> typeOfContainer >> name >> count) {
        if (typeOfContainer == "SET") {
            getContainer(name, sets, setNames, setCount)->deserialize(file, count);
        } else if (typeOfContainer == "STACK") {
            getContainer(name, stacks, stackNames, stackCount)->deserialize(file, count);
        } else if (typeOfContainer == "QUEUE") {
            getContainer(name, queues, queueNames, queueCount)->deserialize(file, count);
        } else if (typeOfContainer == "HASH") {
            getContainer(name, hashes, hashNames, hashCount)->deserialize(file, count);
        }
    }
}
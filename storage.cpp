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
    containers[count] = new T();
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
                    targetSet->get(element);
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

void saveToFile(const string& filename) {
    ofstream outputStream(filename);
    if (!outputStream) return;

    string* elementBuffer = new string[MAXELEMENTS];
    HashTable::hashNode* pairBuffer = new HashTable::hashNode[MAXELEMENTS];

    for (int i = 0; i < setCount; ++i) {
        int elementCount = 0;
        sets[i]->getAllKeys(elementBuffer, MAXELEMENTS, elementCount);
        if (elementCount > 0) {
            outputStream << "SET " << setNames[i] << " " << elementCount;
            for (int j = 0; j < elementCount; ++j) {
                outputStream << " " << elementBuffer[j];
            }
            outputStream << "\n";
        }
    }

    for (int i = 0; i < stackCount; ++i) {
        int elementCount = 0;
        stacks[i]->getAll(elementBuffer, MAXELEMENTS, elementCount);
        if (elementCount > 0) {
            outputStream << "STACK " << stackNames[i] << " " << elementCount;
            for (int j = 0; j < elementCount; ++j) {
                outputStream << " " << elementBuffer[j];
            }
            outputStream << "\n";
        }
    }

    for (int i = 0; i < queueCount; ++i) {
        int elementCount = 0;
        queues[i]->getAll(elementBuffer, MAXELEMENTS, elementCount);
        if (elementCount > 0) {
            outputStream << "QUEUE " << queueNames[i] << " " << elementCount;
            for (int j = 0; j < elementCount; ++j) {
                outputStream << " " << elementBuffer[j];
            }
            outputStream << "\n";
        }
    }

    for (int i = 0; i < hashCount; ++i) {
        int pairCount = 0;
        hashes[i]->getPairs(pairBuffer, MAXELEMENTS, pairCount);
        if (pairCount > 0) {
            outputStream << "HASH " << hashNames[i] << " " << pairCount;
            for (int j = 0; j < pairCount; ++j) {
                outputStream << " " << pairBuffer[j].key << " " << pairBuffer[j].value;
            }
            outputStream << "\n";
        }
    }

    delete[] elementBuffer;
    delete[] pairBuffer;
}

void loadFromFile(const string& filename) {
    ifstream inputStream(filename);
    if (!inputStream) return;

    string containerType, containerName;
    int elementCount;

    while (inputStream >> containerType >> containerName >> elementCount) {
        
        if (containerType == "SET") {
            Set* targetSet = getContainer(containerName, sets, setNames, setCount);
            for (int i = 0; i < elementCount; ++i) {
                string element;
                inputStream >> element;
                targetSet->add(element);
            }
        } 
        else if (containerType == "STACK") {
            Stack<string>* targetStack = getContainer(containerName, stacks, stackNames, stackCount);
            if (elementCount > 0) {
                string* stackBuffer = new string[elementCount];
            }
            string* stackBuffer = new string[1];
            for (int i = 0; i < elementCount; ++i) {
                inputStream >> stackBuffer[i];
            }
            for (int i = elementCount - 1; i >= 0; --i) {
                targetStack->stackPush(stackBuffer[i]);
            }
            delete[] stackBuffer;
        } 
        else if (containerType == "QUEUE") {
            Queue<string>* targetQueue = getContainer(containerName, queues, queueNames, queueCount);
            for (int i = 0; i < elementCount; ++i) {
                string element;
                inputStream >> element;
                targetQueue->push(element);
            }
        } 
        else if (containerType == "HASH") {
            HashTable* targetHash = getContainer(containerName, hashes, hashNames, hashCount);
            for (int i = 0; i < elementCount; ++i) {
                string hashKey, hashValue;
                inputStream >> hashKey >> hashValue;
                targetHash->insert(hashKey, hashValue);
            }
        }
    }
}
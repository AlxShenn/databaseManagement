#pragma once

#include "include/hashTable.h"
#include "include/queue.h"
#include "include/set.h"
#include "include/stack.h"
#include <iostream>

using namespace std;

enum class CommandType {
    SADD, SREM, SISMEMBER,
    SPUSH, SPOP,
    QPUSH,QPOP,
    HSET, HDEL, HGET,
    UNKNOWN
};

CommandType getCommand(const string& str);

template <typename T>
T* getContainer( const string& name, T** containers, string* names, int& count);

void requestProcessing( const string& request);

void saveToFile(const string& filename);
void loadFromFile(const string& filename);
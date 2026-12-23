#ifndef COMCHANNEL_HH
#define COMCHANNEL_HH

#include <mutex>
#include <string>
#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "Port.hh"
    
using namespace std;

class ComChannel {
    mutex Guard;
    int Socket = -1;
public:
    ~ComChannel();
    
    void Print(const string &Msg);
    bool OpenConnection();
    bool Send(const string &Msg);
    void CloseConnection();
};

#endif
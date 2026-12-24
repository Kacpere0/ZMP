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

    // otwiera polaczenie z serwerem graficznym
    bool OpenConnection();

    // wysyla Msg do serwera graficznego
    bool Send(const string &Msg);

    // bezpiecznie zamyka polaczenie z serwerem
    void CloseConnection();
};

#endif
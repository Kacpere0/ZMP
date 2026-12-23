#include "ComChannel.hh"

void ComChannel::Print(const string &Msg) {
    lock_guard<mutex> Lock(Guard);

    cout << Msg;
}

bool ComChannel::OpenConnection() {
    struct sockaddr_in  DaneAdSerw;

    bzero((char *)&DaneAdSerw,sizeof(DaneAdSerw));

    DaneAdSerw.sin_family = AF_INET;
    DaneAdSerw.sin_addr.s_addr = inet_addr("127.0.0.1");
    DaneAdSerw.sin_port = htons(PORT);


    this->Socket = socket(AF_INET,SOCK_STREAM,0);

    if (Socket < 0) {
        cerr << "*** Blad otwarcia gniazda." << endl;
        return false;
    }

    if (connect(Socket,(struct sockaddr*)&DaneAdSerw,sizeof(DaneAdSerw)) < 0)
    {
        cerr << "*** Brak mozliwosci polaczenia do portu: " << PORT << endl;
        close(Socket);
        Socket = -1;
        return false;
    }
    return true;
}

bool ComChannel::Send(const std::string &Msg) {
    lock_guard<mutex> Lock(Guard);
    
    const char *sMsg = Msg.c_str();
    ssize_t  IlWyslanych = 0;
    ssize_t  IlDoWyslania = (ssize_t) strlen(sMsg);

    while (IlDoWyslania > 0 && (IlWyslanych = write(Socket, sMsg, IlDoWyslania)) > 0) {
        IlDoWyslania -= IlWyslanych;
        sMsg += IlWyslanych;
    }
    if (IlWyslanych < 0) {
        cerr << "*** Blad przeslania napisu." << endl;
        return false;
    }

    return true;
}

void ComChannel::CloseConnection() {
    if (Socket >= 0) {
        Send("Close\n");
        close(Socket);
        Socket = -1;
    }
}

ComChannel::~ComChannel() {
    CloseConnection();
}
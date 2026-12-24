#ifndef PROGRAMINTERPRETER_HH
#define PROGRAMINTERPRETER_HH

#include "Set4LibInterfaces.hh"
#include "Scene.hh"
#include "ComChannel.hh"
#include "xmlinterp.hh"
#include <xercesc/sax2/SAX2XMLReader.hpp>
#include <xercesc/sax2/XMLReaderFactory.hpp>
#include <iostream>
#include <fstream>

using namespace std;
using namespace xercesc;

class ProgramInterpreter {
    Set4LibInterfaces LibManager;
    ComChannel CtrlChannel;
    Scene Scn;

    // czyta plik konfiguracyjny XML
    bool ReadFile(const std::string &ConfigDir, Configuration &rConfig);
public:
    ProgramInterpreter() = default;
    
    // inicjuje program (laduje wtyczki, objekty, ustala komunikacje z serwerem graficznym)
    bool Init(const std::string &ConfigDir);

    // wykonuje program
    bool ExecProgram(const char* FileName_Prog);

    // zamyka polaczenie z serwerem
    void CloseConnection() { CtrlChannel.CloseConnection(); }
};

#endif
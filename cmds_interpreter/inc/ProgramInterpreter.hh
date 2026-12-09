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

    bool ReadFile(const std::string &ConfigDir, Configuration &rConfig);
public:
    ProgramInterpreter() = default;
    bool Init(const std::string &ConfigDir);
    bool ExecProgram(const char* FileName_Prog);
};

#endif
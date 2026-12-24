#include "ProgramInterpreter.hh"

bool ProgramInterpreter::ReadFile(const std::string &ConfigDir, Configuration &rConfig)
{
    try {
             XMLPlatformUtils::Initialize();
    }
    catch (const XMLException& toCatch) {
             char* message = XMLString::transcode(toCatch.getMessage());
             cerr << "Error during initialization! :\n";
             cerr << "Exception message is: \n"
                  << message << "\n";
             XMLString::release(&message);
             return false;
    }
    SAX2XMLReader* pParser = XMLReaderFactory::createXMLReader();
    pParser->setFeature(XMLUni::fgSAX2CoreNameSpaces, true);
    pParser->setFeature(XMLUni::fgSAX2CoreValidation, true);
    pParser->setFeature(XMLUni::fgXercesDynamic, false);
    pParser->setFeature(XMLUni::fgXercesSchema, true);
    pParser->setFeature(XMLUni::fgXercesSchemaFullChecking, true);
    pParser->setFeature(XMLUni::fgXercesValidationErrorAsFatal, true);
    DefaultHandler* pHandler = new XMLInterp4Config(rConfig);
    pParser->setContentHandler(pHandler);
    pParser->setErrorHandler(pHandler);

    try {
        std::string xsdPath = ConfigDir + "/config.xsd";
        std::string xmlPath = ConfigDir + "/config.xml";

        if (!pParser->loadGrammar(xsdPath.c_str(), xercesc::Grammar::SchemaGrammarType, true)) {
        cerr << "!!! Plik grammar/actions.xsd, '" << endl
             << "!!! ktory zawiera opis gramatyki, nie moze zostac wczytany."
             << endl;
        return false;
        }
        pParser->setFeature(XMLUni::fgXercesUseCachedGrammarInParse, true);
        pParser->parse(xmlPath.c_str());
    }
    catch (const XMLException& Exception) {
             char* sMessage = XMLString::transcode(Exception.getMessage());
             cerr << "Informacja o wyjatku: \n"
                  << "   " << sMessage << "\n";
             XMLString::release(&sMessage);
             return false;
    }
    catch (const SAXParseException& Exception) {
             char* sMessage = XMLString::transcode(Exception.getMessage());
             char* sSystemId = xercesc::XMLString::transcode(Exception.getSystemId());
             cerr << "Blad! " << endl
                  << "    Plik:  " << sSystemId << endl
                  << "   Linia: " << Exception.getLineNumber() << endl
                  << " Kolumna: " << Exception.getColumnNumber() << endl
                  << " Informacja: " << sMessage 
                  << endl;
             XMLString::release(&sMessage);
             XMLString::release(&sSystemId);
             return false;
    }
    catch (...) {
             cout << "Zgloszony zostal nieoczekiwany wyjatek!\n" ;
             return false;
    }
    delete pParser;
    delete pHandler;
    return true;
}

bool ProgramInterpreter::Init(const std::string &ConfigDir) {
    Configuration Config;

    if (!ReadFile(ConfigDir, Config)) {
        cerr << "!!! Blad przy wczytywaniu pliku konfiguracyjnego" << endl;
        return false;
    }

    for (const GeomObjConfig &objCfg : Config.GetObjects()) {
        if (!Scn.AddGeomObj(objCfg)) {
            cerr << "!!! Blad przy dodawaniu obiektu: " << objCfg.Name << endl;
            return false;
        }
    }

    for (const std::string &libName : Config.GetLibs()) {
        if (!LibManager.AddPlugin(libName)) {
            cerr << "!!! Blad przy ladowaniu wtyczki: " << libName << endl;
            return false;
        }
    }

    cout << "\n--- Obslugiwane polecenia ---" << endl;
    for (const Set4LibInterfaces::value_type &pair : LibManager) {
        AbstractInterp4Command *pCmd = pair.second->CreateCmd();
        if (pCmd) {
            pCmd->PrintSyntax();
            delete pCmd;
        }
    }

    cout << "\n--- Zawartosc sceny ---" << endl;
    for (const Scene::value_type &pair : Scn) {
        pair.second->Print();
    }
    cout << endl;

    // komunikacja z serwerem graficznym
    if (!CtrlChannel.OpenConnection()) {
        cerr << "!!! Blad przy otwieraniu polaczenia z serwerem graficznym" << endl;
        return false;
    }
    CtrlChannel.Send("Clear\n");

    for (const Scene::value_type &pair : Scn) {
        CtrlChannel.Send(pair.second->GetAddCmd());
    }

    return true;
}

bool ProgramInterpreter::ExecProgram(const char* FileName_Prog) {
    ifstream file(FileName_Prog);
    if (!file.is_open()) {
        cerr << "!!! Nie udało się załadować pliku: " << FileName_Prog << endl;
        return false;
    }

    string cmdName;
    while(file >> cmdName) {
        shared_ptr<LibInterface> plugin = this->LibManager.FindPlugin(cmdName);
        if (!plugin) {
            cerr << "!!! Nie znaleziono wtyczki obsługującej polecenie: " << cmdName << endl;
            return false; 
        }

        AbstractInterp4Command *pInterp = plugin->CreateCmd();
        if (!pInterp) {
            cerr << "!!! Błąd przy tworzeniu instancji interpretera polecenia: " << cmdName << endl;
            return false;
        }
        
        if (!pInterp->ReadParams(file)) {
            cerr << "!!! Błąd wczytywania parametrów dla polecenia: " << cmdName << endl;
            delete pInterp;
            return false;
        }

        if(!pInterp->ExecCmd(this->Scn, this->CtrlChannel)) {
            cerr << "!!! Błąd wykonywania polecenia dla: " << cmdName << endl;
            delete pInterp;
            return false;
        }
        delete pInterp;
    }
    return true;
}
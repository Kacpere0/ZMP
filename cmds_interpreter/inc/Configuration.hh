#ifndef CONFIGURATION_HH
#define CONFIGURATION_HH

#include <list>
#include <string>
#include "g3dVector.hh"

// struktura ulatwiajaca przechowywanie parametrow klasy GeomObject
struct GeomObjConfig {
    std::string Type;
    std::string Name;
    g3d::Vector Shift = {0, 0, 0};
    g3d::Vector Scale = {1, 1, 1};
    g3d::Vector RotXYZ_deg = {0, 0, 0};
    g3d::Vector Trans_m = {0, 0, 0};
    geom::Vector<int, 3> RGB = {128, 128, 128};
};

class Configuration {
    std::list<std::string> LibNames;
    std::list<GeomObjConfig> Objects;
public:
    void AddLib(const std::string &LibName) { LibNames.push_back(LibName); }
    void AddObject(const GeomObjConfig &Obj) { Objects.push_back(Obj); }

    const std::list<std::string>& GetLibs() const { return LibNames; }
    const std::list<GeomObjConfig>& GetObjects() const { return Objects; }
};

#endif
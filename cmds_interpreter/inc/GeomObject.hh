#ifndef GEOMOBJECT_HH
#define GEOMOBJECT_HH

#include <mutex>
#include "g3dVector.hh"
#include "Configuration.hh"

class GeomObject {
    std::string Name;
    std::string Type;

    g3d::Vector Shift;
    g3d::Vector Scale;
    geom::Vector<int, 3> RGB;
    g3d::Vector Pos_m;
    g3d::Vector RotAng_deg;

    std::mutex Guard;
public:
    GeomObject() = default;
    GeomObject(const GeomObjConfig &Cfg);
    
    void Print() const;

    void SetName(const std::string &name);

    const std::string &GetName() const;
    const g3d::Vector &GetPos_m() const;
    const g3d::Vector &GetRotAng_deg() const;
    
    g3d::Vector &UsePos_m();
    g3d::Vector &UseRotAng_deg();
    std::mutex &UseGuard();

    // formatuje parametry GeomObject pod serwer graficzny i zwraca gotowy string
    std::string GetAddCmd() const;

    // formatuje aktualizacje GeomObject pod serwer graficzny i zwraca gotowy string
    std::string GetUpdateCmd() const;
};

#endif
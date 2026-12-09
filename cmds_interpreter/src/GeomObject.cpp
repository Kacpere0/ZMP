#include "GeomObject.hh"

GeomObject::GeomObject(const GeomObjConfig &Cfg)
    : Name(Cfg.Name),
      Type(Cfg.Type),
      Shift(Cfg.Shift),
      Scale(Cfg.Scale),
      RGB(Cfg.RGB),
      Pos_m(Cfg.Trans_m),
      RotAng_deg(Cfg.RotXYZ_deg)
{}

void GeomObject::Print() const {
    std::cout << "Name " << Name << "  Typ " << Type << "\n"
              << "  RotXYZ_deg=" << RotAng_deg
              << "  Scale=" << Scale
              << "  Shift=" << Shift
              << "  Trans_m=" << Pos_m
              << "  RGB=" << RGB << std::endl;
}

void GeomObject::SetName(const std::string &name) { Name = name; }

g3d::Vector &GeomObject::UsePos_m() { return this->Pos_m; }
g3d::Vector &GeomObject::UseRotAng_deg() { return this->RotAng_deg; }

const std::string &GeomObject::GetName() const { return Name; }
const g3d::Vector &GeomObject::GetPos_m() const { return Pos_m; }
const g3d::Vector &GeomObject::GetRotAng_deg() const { return RotAng_deg; }

std::mutex &GeomObject::UseGuard() { return Guard; }
#include "GeomObject.hh"

// template formatujący wektor do postaci akceptowalnej przez serwer graficzny
template <typename T>
static std::string FormatVec(const geom::Vector<T, 3> &v) {
    std::ostringstream oss;
    oss << "(" << v[0] << "," << v[1] << "," << v[2] << ")";
    return oss.str(); 
}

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

std::string GeomObject::GetAddCmd() const {
    std::ostringstream oss;
    oss << "AddObj Name=" << Name
        << " Type=" << Type
        << " Shift=" << FormatVec(Shift)
        << " Scale=" << FormatVec(Scale)
        << " RotXYZ_deg=" << FormatVec(RotAng_deg)
        << " Trans_m=" << FormatVec(Pos_m)
        << " RGB=" << FormatVec(RGB) << "\n";
    return oss.str();
}

std::string GeomObject::GetUpdateCmd() const {
    std::ostringstream oss;
    oss << "UpdateObj Name=" << Name
        << " RotXYZ_deg=" << FormatVec(RotAng_deg)
        << " Trans_m=" << FormatVec(Pos_m) << "\n";
    return oss.str();
}
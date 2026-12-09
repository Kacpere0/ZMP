#include "Scene.hh"

bool Scene::AddGeomObj(const GeomObjConfig &Cfg) {
    std::shared_ptr<GeomObject> pGeom = std::make_shared<GeomObject>(Cfg);

    (*this)[pGeom->GetName()] = pGeom;

    return true;
}

std::shared_ptr<GeomObject> Scene::FindGeomObj(const std::string &ObjName) {
    map_itGeom it = this->find(ObjName);

    if (it == this->end()) {
        return nullptr;
    }

    return it->second;
}
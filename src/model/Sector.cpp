#include "Sector.hpp"

namespace smartfarm {

    Sector::Sector(int id, std::string name, double x, double y, double width, double height, SectorState state, double soilMoisture, double temperature)
        :: id_(id), name_(name), x_(x), y_(y), width_(width), height_(height), soilMoisture_(soilMoisture), temperature_(temperature){}

    int Sector::getId() const {
        return id_;
    }

    string Sector::getName() const {
        return name_;
    }

    double Sector::getX() const {
        return x_;
    }

    double Sector::getY() const {
        return y_;
    }

    double Sector::getWidth() const {
        return width_;
    }

    double Sector::getHeight() const {
        return height_;
    }

    SectorState Sector::getState() const {
        return SectorState_;
    }

    double Sector::getSoilMoisture() const {
        return soilMoisture_;
    }

    double Sector::getTemperature() const {
        return temperature_;
    }

    void setState(SectorState state){
        SectorState::Normal;
    }

}
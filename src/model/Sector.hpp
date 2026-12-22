#pragma once
#include "SectorState.hpp"
#include <string>

namespace smartfarm{

    class Sector{
    private:
        int id_;
        std::string name_;
        double x_;
        double y_;
        double width_;
        double height_;
        SectorState state_;
        double soilMoisture_;
        double temperature_;

    public:
        Sector(int id, std::string name, double x, double y, double width, double height, double soilMoisture, double temperature);

        int getId() const;
        std::string getName() const;
        double getX() const;
        double getY() const;
        double getWidth() const;
        double getHeight() const;
        SectorState getState() const;
        double getSoilMoisture() const;
        double getTemperature() const;

        void setState(SectorState state);
    };

}

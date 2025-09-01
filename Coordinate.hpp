struct Coordinate {
    Coordinate() {}
    Coordinate(float _longitude, float _latitude): longitude(_longitude), latitude(_latitude) {}
    bool operator==(const Coordinate & arg) const {
        return (longitude == arg.longitude && latitude == arg.latitude);
    }
    float longitude;
    float latitude;
};
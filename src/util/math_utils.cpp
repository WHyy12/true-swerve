namespace util {
    
    double deg_to_rad(double deg) {
        return deg * 3.141592653589793 / 180.0;
    }

    double rad_to_deg(double rad) {
        return rad * 180.0 / 3.141592653589793;
    }

    double clamp(double val, double min, double max) {
        return val < min ? min : (val > max ? max : val);
    }

    int clamp(int val, int min, int max) {
        return val < min ? min : (val > max ? max : val);
    }
} // util
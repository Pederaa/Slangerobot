#pragma once

class joint{
    private:
        double theta = 0; // Absolute angle of the link
        double phi = 0; // Relative angle between this and the next link
        double x;
        double y;

        double l;

        double phi_ref;

        public:
            joint();
            ~joint(){};

            void set_theta(double new_theta){this->theta = new_theta;}
            void set_phi(double new_phi){this->phi = new_phi;}
            void set_phi_ref(double new_phiref){ this->phi_ref = new_phiref;}

            double get_theta(){return this->theta;}
            double get_phi(){return this->phi;}
    };

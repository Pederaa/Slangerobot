class joint{
    private:
        double theta = 0; // Absolute angle of the link
        double phi = 0; // Relative angle between this and the next link
        double x;
        double y;

        double l;

        public:
            joint();
            ~joint();

            void setTheta(double new_theta){this->theta = new_theta;}
            void setPhi(double new_phi){this->phi = new_phi;}

            double getTheta(){return this->theta;}
            double getPhi(){return this->phi;}
    };

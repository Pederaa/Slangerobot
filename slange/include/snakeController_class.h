#include <vector>
#include <array>

#include <joint_class.h>

class snakeController
{
private:
    int numberOfLinks;
    int numberOfJoints;
    std::vector<std::array<double, 2>> SCpoints;
    std::vector<double> SCangles;

    std::vector<joint> joints;

    double s_head{2};
    double s_end{2};
    std::vector<std::array<int, 2>> shapeCurveParamaters;

    std::vector<std::array<double, 2>> delta_GS;
    std::vector<std::array<double, 2>> alpha_GS;
    

public:
    snakeController(int numberOfLinks);
    ~snakeController();
    std::array<double, 2> bezier_point(int i, double s);
    std::array<double, 2> shape_curve_point(double s);
    std::array<double, 2> intermediate_point(int i);
    void updatePhi();

};
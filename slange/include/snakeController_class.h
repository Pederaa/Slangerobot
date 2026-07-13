#include <vector>
#include <array>

#include <joint_class.h>
#include <scp_class.h>

class snakeController
{
private:
    int numberOfLinks;
    int numberOfJoints;
    std::vector<SCP> SCpoints;
    std::vector<double> SCangles;

    std::vector<joint> joints;

    double s_head;
    double s_end;
    std::vector<double> shapeCurveParamaters;

    std::vector<std::array<double, 2>> delta_GS;
    std::vector<std::array<double, 2>> alpha_GS;

    double d_shead;
    

public:
    snakeController(int numberOfLinks);
    ~snakeController();
    std::array<double, 2> bezier_point(int i, double s);
    std::array<double, 2> shape_curve_point(double s);
    std::array<double, 2> intermediate_point(int i);
    void updatePhi();

    void shiftShapeCurveParams();
    void updateReferenceAngles();
    void extendShapeCurve();
};
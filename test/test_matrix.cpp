#include "matrix.h"


using namespace jbutils;

int main(int argc, char ** argv)
{
    Matrix<double, ColMajor> A(4,4);

    double a = A[0];
    double b = A.at(1,1);
    A[0] = 1.0;
    A.at(1,1) = 2.0;

    std::ofstream out;
    out.open("test.out");

    A.print();
    A.write(out);

    out.close();

    A.destroy();

    return 0;
}

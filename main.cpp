#include "matrix/matrix.hpp"
#include "matrix/ops.hpp"
#include <iostream>
#include <stdexcept>

using namespace std;

int main()
{
    Matrix a(3, 3);

    double value = 1;
    for(int r = 0; r < 3; r++)
    {
        for(int c = 0; c < 3; c++)
        {
            a.at(r, c) = value;
            value++;
        }
    }

    cout << "Matrix A:" << endl;
    a.print();

    cout << "Row 1, col 2: " << a.at(1, 2) << endl;

    // Case 1: same size, add should work
    Matrix b(3, 3);
    b.fill(10.0);
    cout << "Matrix B:" << endl;
    b.print();

    Matrix sum = add(a, b);
    cout << "A + B:" << endl;
    sum.print();

    // Case 2: different size, add should throw an error
    Matrix c(2, 2);
    c.fill(1.0);
    try
    {
        Matrix bad = add(a, c);
        cout << "FAIL: add did not throw" << endl;
    }
    catch(const invalid_argument& e)
    {
        cout << "Different sizes, caught: " << e.what() << endl;
    }

    // Subtract, case 1: same size, should work
    Matrix diff = subtract(b, a);
    cout << "B - A:" << endl;
    diff.print();

    // Subtract, case 2: different size, should throw an error
    try
    {
        Matrix bad = subtract(a, c);
        cout << "FAIL: subtract did not throw" << endl;
    }
    catch(const invalid_argument& e)
    {
        cout << "Different sizes, caught: " << e.what() << endl;
    }

    // Multiply, case 1: same size, should work
    Matrix product = multiply(a, b);
    cout << "A * B (matching slots):" << endl;
    product.print();

    // Multiply, case 2: different size, should throw an error
    try
    {
        Matrix bad = multiply(a, c);
        cout << "FAIL: multiply did not throw" << endl;
    }
    catch(const invalid_argument& e)
    {
        cout << "Different sizes, caught: " << e.what() << endl;
    }

    return 0;
}

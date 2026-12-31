#include "matrix/matrix.hpp"
#include "matrix/ops.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

int passed = 0;
int failed = 0;

// Build a matrix from a list of numbers, row by row
Matrix make(int rows, int cols, vector<double> values)
{
    Matrix m(rows, cols);
    for(int r = 0; r < rows; r++)
    {
        for(int c = 0; c < cols; c++)
        {
            m.at(r, c) = values[r * cols + c];
        }
    }
    return m;
}

// Build a matrix with the same number in every slot
Matrix filled(int rows, int cols, double value)
{
    Matrix m(rows, cols);
    m.fill(value);
    return m;
}

// Same size, and every slot equal (allowing for tiny rounding errors)
bool same(const Matrix& a, const Matrix& b)
{
    if(a.getRows() != b.getRows() || a.getCols() != b.getCols()) return false;
    for(int r = 0; r < a.getRows(); r++)
    {
        for(int c = 0; c < a.getCols(); c++)
        {
            double allowed = 1e-9 * max(1.0, fabs(b.at(r, c)));
            if(!(fabs(a.at(r, c) - b.at(r, c)) <= allowed)) return false;
        }
    }
    return true;
}

void report(string name, bool ok)
{
    cout << (ok ? "PASS  " : "FAIL  ") << name << endl;
    if(ok) passed++;
    else failed++;
}

// dot(a, b) should equal expected
void check(string name, const Matrix& a, const Matrix& b, Matrix expected)
{
    Matrix got = dot(a, b);
    bool ok = same(got, expected);
    report(name, ok);
    if(!ok && expected.getRows() * expected.getCols() <= 16)
    {
        cout << "  expected:" << endl;
        expected.print();
        cout << "  got:" << endl;
        got.print();
    }
}

// dot(a, b) should throw invalid_argument
void checkThrows(string name, const Matrix& a, const Matrix& b)
{
    bool threw = false;
    try
    {
        dot(a, b);
    }
    catch(const invalid_argument& e)
    {
        threw = true;
    }
    report(name, threw);
}

// transpose(m) should equal expected
void checkTranspose(string name, const Matrix& m, Matrix expected)
{
    Matrix got = transpose(m);
    bool ok = same(got, expected);
    report(name, ok);
    if(!ok && expected.getRows() * expected.getCols() <= 16)
    {
        cout << "  expected:" << endl;
        expected.print();
        cout << "  got:" << endl;
        got.print();
    }
}

void testDot()
{
    cout << "===== dot =====" << endl;
    Matrix a = make(2, 2, {1, 2, 3, 4});
    Matrix b = make(2, 2, {5, 6, 7, 8});
    Matrix x = make(2, 3, {1, 2, 3, 4, 5, 6});
    Matrix y = make(3, 2, {7, 8, 9, 10, 11, 12});
    Matrix identity = make(2, 2, {1, 0, 0, 1});

    cout << "-- Shapes --" << endl;
    check("1.  2x2 . 2x2", a, b, make(2, 2, {19, 22, 43, 50}));
    check("2.  2x3 . 3x2 gives 2x2", x, y, make(2, 2, {58, 64, 139, 154}));
    check("3.  3x2 . 2x3 gives 3x3", y, x,
          make(3, 3, {39, 54, 69, 49, 68, 87, 59, 82, 105}));
    check("4.  1x1 . 1x1", make(1, 1, {3}), make(1, 1, {4}), make(1, 1, {12}));
    check("5.  row . column gives one number",
          make(1, 3, {1, 2, 3}), make(3, 1, {4, 5, 6}), make(1, 1, {32}));
    check("6.  column . row gives a full grid",
          make(3, 1, {1, 2, 3}), make(1, 3, {4, 5, 6}),
          make(3, 3, {4, 5, 6, 8, 10, 12, 12, 15, 18}));
    check("7.  matrix . column", x, make(3, 1, {1, 0, 2}), make(2, 1, {7, 16}));

    cout << "-- Special matrices --" << endl;
    check("8.  A . identity = A", a, identity, a);
    check("9.  identity . A = A", identity, a, a);
    check("10. A . zeros = zeros", a, filled(2, 2, 0), filled(2, 2, 0));
    report("11. order matters: A.B is not B.A", !same(dot(a, b), dot(b, a)));

    cout << "-- Kinds of numbers --" << endl;
    check("12. negative numbers", make(2, 2, {-1, 2, 3, -4}), b,
          make(2, 2, {9, 10, -13, -14}));
    check("13. positives and negatives cancel to 0",
          make(1, 2, {1, -1}), make(2, 1, {5, 5}), make(1, 1, {0}));
    check("14. decimals", make(1, 2, {0.5, 0.25}), make(2, 1, {0.5, 0.5}),
          make(1, 1, {0.375}));
    check("15. very small numbers", make(1, 1, {0.001}), make(1, 1, {0.001}),
          make(1, 1, {0.000001}));
    check("16. very large numbers", make(1, 1, {100000}), make(1, 1, {100000}),
          make(1, 1, {10000000000.0}));

    cout << "-- Wrong sizes must throw --" << endl;
    checkThrows("17. 2x3 . 2x3 throws", x, x);
    checkThrows("18. 3x1 . 3x1 throws", filled(3, 1, 1), filled(3, 1, 1));

    cout << "-- Bigger picture --" << endl;
    check("19. MNIST size: 100x784 . 784x1",
          filled(100, 784, 1), filled(784, 1, 2), filled(100, 1, 1568));
    dot(x, y);
    report("20. dot does not change its inputs",
           same(x, make(2, 3, {1, 2, 3, 4, 5, 6})) &&
           same(y, make(3, 2, {7, 8, 9, 10, 11, 12})));
}

void testTranspose()
{
    cout << endl << "===== transpose =====" << endl;
    Matrix a = make(2, 2, {1, 2, 3, 4});
    Matrix b = make(2, 2, {5, 6, 7, 8});
    Matrix x = make(2, 3, {1, 2, 3, 4, 5, 6});
    Matrix y = make(3, 2, {7, 8, 9, 10, 11, 12});
    Matrix identity = make(3, 3, {1, 0, 0, 0, 1, 0, 0, 0, 1});
    Matrix symmetric = make(3, 3, {1, 2, 3, 2, 5, 6, 3, 6, 9});

    cout << "-- Shapes --" << endl;
    checkTranspose("1.  2x3 becomes 3x2", x, make(3, 2, {1, 4, 2, 5, 3, 6}));
    checkTranspose("2.  3x2 becomes 2x3", y, make(2, 3, {7, 9, 11, 8, 10, 12}));
    checkTranspose("3.  2x2", a, make(2, 2, {1, 3, 2, 4}));
    checkTranspose("4.  3x3", make(3, 3, {1, 2, 3, 4, 5, 6, 7, 8, 9}),
                   make(3, 3, {1, 4, 7, 2, 5, 8, 3, 6, 9}));
    checkTranspose("5.  1x1 stays the same", make(1, 1, {7}), make(1, 1, {7}));
    checkTranspose("6.  row becomes column", make(1, 4, {1, 2, 3, 4}),
                   make(4, 1, {1, 2, 3, 4}));
    checkTranspose("7.  column becomes row", make(4, 1, {1, 2, 3, 4}),
                   make(1, 4, {1, 2, 3, 4}));
    checkTranspose("8.  2x4 becomes 4x2", make(2, 4, {1, 2, 3, 4, 5, 6, 7, 8}),
                   make(4, 2, {1, 5, 2, 6, 3, 7, 4, 8}));

    cout << "-- Special matrices --" << endl;
    checkTranspose("9.  identity stays the same", identity, identity);
    checkTranspose("10. 2x3 zeros become 3x2 zeros", filled(2, 3, 0), filled(3, 2, 0));
    checkTranspose("11. symmetric matrix stays the same", symmetric, symmetric);
    checkTranspose("12. one lone number moves (0,2) to (2,0)",
                   make(3, 3, {0, 0, 9, 0, 0, 0, 0, 0, 0}),
                   make(3, 3, {0, 0, 0, 0, 0, 0, 9, 0, 0}));

    cout << "-- Kinds of numbers --" << endl;
    checkTranspose("13. negative numbers", make(2, 2, {-1, 2, -3, -4}),
                   make(2, 2, {-1, -3, 2, -4}));
    checkTranspose("14. decimals", make(2, 2, {0.5, 0.25, 1.75, 2.125}),
                   make(2, 2, {0.5, 1.75, 0.25, 2.125}));
    checkTranspose("15. very small and very large", make(1, 2, {0.000001, 10000000000.0}),
                   make(2, 1, {0.000001, 10000000000.0}));

    cout << "-- Math rules --" << endl;
    report("16. transposing twice gives the original", same(transpose(transpose(x)), x));
    report("17. T(A + B) = T(A) + T(B)",
           same(transpose(add(a, b)), add(transpose(a), transpose(b))));
    report("18. T(A . B) = T(B) . T(A)",
           same(transpose(dot(x, y)), dot(transpose(y), transpose(x))));

    cout << "-- Bigger picture --" << endl;
    // Every slot gets a different number, so any misplaced one is caught
    Matrix big(100, 784);
    Matrix bigExpected(784, 100);
    for(int r = 0; r < 100; r++)
    {
        for(int c = 0; c < 784; c++)
        {
            big.at(r, c) = r * 784 + c;
            bigExpected.at(c, r) = r * 784 + c;
        }
    }
    checkTranspose("19. MNIST size: 100x784 becomes 784x100", big, bigExpected);
    transpose(x);
    report("20. transpose does not change its input",
           same(x, make(2, 3, {1, 2, 3, 4, 5, 6})));
}

int main()
{
    testDot();
    testTranspose();

    cout << endl << passed << " passed, " << failed << " failed" << endl;
    return failed == 0 ? 0 : 1;
}

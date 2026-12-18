// Lab 2-2: Functions, Sequences, Summations, and Matrices
// Discrete Mathematics, Chapter 2 (Rosen, 8th ed.)
// Build: g++ -std=c++17 -Wall -Wextra -pedantic Lab2-2.cpp -o Lab2-2

#include <cmath>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// ---------------------------------------------------------------------------
// Common helpers
// ---------------------------------------------------------------------------
void heading(int number, const string& title) {
    cout << "\n============================================================\n";
    cout << "Activity " << number << " - " << title << '\n';
    cout << "============================================================\n";
}

void checkBool(const string& label, bool condition, bool& allPass) {
    cout << "  " << label << ": " << (condition ? "PASS" : "FAIL") << '\n';
    allPass = allPass && condition;
}

template <typename T>
string sequenceText(const vector<T>& values) {
    string result = "[";
    for (size_t i = 0; i < values.size(); ++i) {
        if (i > 0) result += ", ";
        result += to_string(values[i]);
    }
    result += "]";
    return result;
}

// ---------------------------------------------------------------------------
// Activity 1 helpers: finite functions as std::map<int,int>
// ---------------------------------------------------------------------------
using Mapping = map<int, int>;
using IntSet = set<int>;

string setText(const IntSet& s) {
    if (s.empty()) return "{}";
    string result = "{";
    bool first = true;
    for (int x : s) {
        if (!first) result += ",";
        result += to_string(x);
        first = false;
    }
    result += "}";
    return result;
}

string mappingText(const Mapping& f) {
    if (f.empty()) return "{}";
    string result = "{";
    bool first = true;
    for (const auto& entry : f) {
        if (!first) result += ", ";
        result += to_string(entry.first) + " -> " + to_string(entry.second);
        first = false;
    }
    result += "}";
    return result;
}

// A std::map cannot store two different outputs for the same key.
// A valid function must map every domain element to exactly one codomain value.
bool validateFunction(const Mapping& f, const IntSet& domain,
                      const IntSet& codomain) {
    for (const auto& entry : f) {
        int input = entry.first;
        int output = entry.second;
        if (domain.count(input) == 0) return false;
        if (codomain.count(output) == 0) return false;
    }
    for (int x : domain) {
        if (f.count(x) == 0) return false;
    }
    return true;
}

IntSet rangeOf(const Mapping& f) {
    IntSet result;
    for (const auto& entry : f) {
        result.insert(entry.second);
    }
    return result;
}

bool isInjective(const Mapping& f) {
    IntSet seenOutputs;
    for (const auto& entry : f) {
        if (!seenOutputs.insert(entry.second).second) return false;
    }
    return true;
}

bool isSurjective(const Mapping& f, const IntSet& domain,
                  const IntSet& codomain) {
    if (!validateFunction(f, domain, codomain)) return false;
    return rangeOf(f) == codomain;
}

bool isBijective(const Mapping& f, const IntSet& domain,
                 const IntSet& codomain) {
    return validateFunction(f, domain, codomain)
        && isInjective(f)
        && isSurjective(f, domain, codomain);
}

// Inverse defined on the range; injectivity is enough for this inverse.
Mapping inverseOnRange(const Mapping& f, const IntSet& domain,
                       const IntSet& codomain) {
    if (!validateFunction(f, domain, codomain)) {
        throw invalid_argument("Cannot invert an invalid function");
    }
    if (!isInjective(f)) {
        throw invalid_argument("Inverse on the range requires injectivity");
    }
    Mapping inverse;
    for (const auto& entry : f) {
        inverse[entry.second] = entry.first;
    }
    return inverse;
}

// Inverse from the declared codomain back to the domain requires bijectivity.
Mapping inverseOnCodomain(const Mapping& f, const IntSet& domain,
                          const IntSet& codomain) {
    if (!isBijective(f, domain, codomain)) {
        throw invalid_argument("Inverse on the codomain requires bijectivity");
    }
    return inverseOnRange(f, domain, codomain);
}

bool isCompositionCompatible(const Mapping& inner, const Mapping& outer) {
    for (const auto& entry : inner) {
        if (outer.count(entry.second) == 0) return false;
    }
    return true;
}

// Returns outer o inner: x -> outer(inner(x)).
Mapping compose(const Mapping& inner, const Mapping& outer) {
    if (!isCompositionCompatible(inner, outer)) {
        throw invalid_argument("Composition requires outer defined on range(inner)");
    }
    Mapping result;
    for (const auto& entry : inner) {
        result[entry.first] = outer.at(entry.second);
    }
    return result;
}

IntSet imageOfSubset(const Mapping& f, const IntSet& subset) {
    IntSet image;
    for (int x : subset) {
        auto it = f.find(x);
        if (it != f.end()) image.insert(it->second);
    }
    return image;
}

Mapping identityMap(const IntSet& s) {
    Mapping id;
    for (int x : s) id[x] = x;
    return id;
}

void describeFunction(const string& name, const Mapping& f,
                      const IntSet& domain, const IntSet& codomain,
                      bool& allPass) {
    cout << "\n" << name << ":\n";
    cout << "  Domain   = " << setText(domain) << '\n';
    cout << "  Codomain = " << setText(codomain) << '\n';
    cout << "  Mapping  = " << mappingText(f) << '\n';

    bool valid = validateFunction(f, domain, codomain);
    checkBool("valid function (every domain element has one image in codomain)",
              valid, allPass);
    if (!valid) return;

    IntSet r = rangeOf(f);
    bool injective = isInjective(f);
    bool surjective = isSurjective(f, domain, codomain);
    bool bijective = isBijective(f, domain, codomain);

    cout << "  Range    = " << setText(r) << '\n';
    checkBool("injective", injective, allPass);
    checkBool("surjective", surjective, allPass);
    checkBool("bijective", bijective, allPass);
}

// ---------------------------------------------------------------------------
// Activity 2 helpers: sequences
// ---------------------------------------------------------------------------
long long arithmeticTerm(int n) {
    return 2 + 3LL * n;
}

long long geometricTermPowerOfTwo(int n) {
    long long value = 1;
    for (int i = 0; i < n; ++i) value *= 2;
    return value;
}

vector<long long> fibonacciTerms(int count) {
    vector<long long> terms;
    if (count <= 0) return terms;
    terms.push_back(0);  // F_0
    if (count == 1) return terms;
    terms.push_back(1);  // F_1
    for (int i = 2; i < count; ++i) {
        terms.push_back(terms[i - 1] + terms[i - 2]);
    }
    return terms;
}

// ---------------------------------------------------------------------------
// Activity 3 helpers: summations
// ---------------------------------------------------------------------------
long long sumK(int n) {
    long long sum = 0;
    for (int k = 1; k <= n; ++k) sum += k;
    return sum;
}

long long closedSumK(long long n) {
    return n * (n + 1) / 2;
}

long long sumK2(int n) {
    long long sum = 0;
    for (int k = 1; k <= n; ++k) sum += 1LL * k * k;
    return sum;
}

long long closedSumK2(long long n) {
    return n * (n + 1) * (2 * n + 1) / 6;
}

long long sumK3(int n) {
    long long sum = 0;
    for (int k = 1; k <= n; ++k) sum += 1LL * k * k * k;
    return sum;
}

long long closedSumK3(long long n) {
    long long triangular = n * (n + 1) / 2;
    return triangular * triangular;
}

// Sum of 2^k for k = 0, 1, ..., n-1. For n = 0 this is the empty sum 0.
long long sumPowersOfTwo(int n) {
    long long sum = 0;
    long long term = 1;
    for (int k = 0; k < n; ++k) {
        sum += term;
        term *= 2;
    }
    return sum;
}

long long closedSumPowersOfTwo(int n) {
    long long power = 1;
    for (int i = 0; i < n; ++i) power *= 2;
    return power - 1;  // 2^n - 1, valid for n = 0 as an empty sum.
}

long long sum2kPlus3(int n) {
    long long sum = 0;
    for (int k = 1; k <= n; ++k) sum += 2LL * k + 3;
    return sum;
}

long long closedSum2kPlus3(long long n) {
    return 2 * closedSumK(n) + 3 * n;
}

long long integerPower(long long base, int exponent) {
    long long result = 1;
    for (int i = 0; i < exponent; ++i) result *= base;
    return result;
}

// General geometric sum: sum_{k=0}^{n-1} r^k.
long long geometricSumLoop(long long r, int n) {
    long long sum = 0;
    long long term = 1;
    for (int k = 0; k < n; ++k) {
        sum += term;
        term *= r;
    }
    return sum;
}

long long geometricSumClosed(long long r, int n) {
    if (r == 1) return n;
    return (integerPower(r, n) - 1) / (r - 1);
}

void checkSummation(const string& label, long long loopValue,
                    long long closedValue, long long expected,
                    bool& allPass) {
    bool ok = (loopValue == closedValue) && (closedValue == expected);
    cout << "  " << label << ": loop = " << loopValue
         << ", closed = " << closedValue
         << ", expected = " << expected
         << " -> " << (ok ? "PASS" : "FAIL") << '\n';
    allPass = allPass && ok;
}

// ---------------------------------------------------------------------------
// Activity 4 helpers: matrices
// ---------------------------------------------------------------------------
using Matrix = vector<vector<int>>;

void printMatrix(const Matrix& m) {
    cout << "[";
    for (size_t i = 0; i < m.size(); ++i) {
        if (i > 0) cout << ", ";
        cout << "[";
        for (size_t j = 0; j < m[i].size(); ++j) {
            if (j > 0) cout << ", ";
            cout << m[i][j];
        }
        cout << "]";
    }
    cout << "]";
}

bool isRectangular(const Matrix& m) {
    if (m.empty()) return true;
    const size_t columnCount = m[0].size();
    for (const auto& row : m) {
        if (row.size() != columnCount) return false;
    }
    return true;
}

size_t matrixRows(const Matrix& m) {
    return m.size();
}

size_t matrixCols(const Matrix& m) {
    return m.empty() ? 0 : m[0].size();
}

bool equalMatrices(const Matrix& a, const Matrix& b) {
    return a == b;
}

Matrix zeroMatrix(size_t r, size_t c) {
    return Matrix(r, vector<int>(c, 0));
}

Matrix identityMatrix(size_t n) {
    Matrix result = zeroMatrix(n, n);
    for (size_t i = 0; i < n; ++i) result[i][i] = 1;
    return result;
}

Matrix addMatrices(const Matrix& a, const Matrix& b) {
    if (!isRectangular(a) || !isRectangular(b)) {
        throw invalid_argument("Addition requires rectangular matrices");
    }
    if (matrixRows(a) != matrixRows(b) || matrixCols(a) != matrixCols(b)) {
        throw invalid_argument("Addition requires equal dimensions");
    }
    Matrix result = a;
    for (size_t i = 0; i < matrixRows(a); ++i) {
        for (size_t j = 0; j < matrixCols(a); ++j) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
    return result;
}

Matrix multiplyMatrices(const Matrix& a, const Matrix& b) {
    if (!isRectangular(a) || !isRectangular(b)) {
        throw invalid_argument("Multiplication requires rectangular matrices");
    }
    if (matrixCols(a) != matrixRows(b)) {
        throw invalid_argument("Multiplication requires cols(A) == rows(B)");
    }
    Matrix result = zeroMatrix(matrixRows(a), matrixCols(b));
    for (size_t i = 0; i < matrixRows(a); ++i) {
        for (size_t j = 0; j < matrixCols(b); ++j) {
            int sum = 0;
            for (size_t k = 0; k < matrixCols(a); ++k) {
                sum += a[i][k] * b[k][j];
            }
            result[i][j] = sum;
        }
    }
    return result;
}

Matrix transpose(const Matrix& a) {
    if (!isRectangular(a)) {
        throw invalid_argument("Transpose requires a rectangular matrix");
    }
    Matrix result = zeroMatrix(matrixCols(a), matrixRows(a));
    for (size_t i = 0; i < matrixRows(a); ++i) {
        for (size_t j = 0; j < matrixCols(a); ++j) {
            result[j][i] = a[i][j];
        }
    }
    return result;
}

Matrix booleanProduct(const Matrix& a, const Matrix& b) {
    if (!isRectangular(a) || !isRectangular(b)) {
        throw invalid_argument("Boolean product requires rectangular matrices");
    }
    if (matrixCols(a) != matrixRows(b)) {
        throw invalid_argument("Boolean product requires cols(A) == rows(B)");
    }
    Matrix result = zeroMatrix(matrixRows(a), matrixCols(b));
    for (size_t i = 0; i < matrixRows(a); ++i) {
        for (size_t j = 0; j < matrixCols(b); ++j) {
            bool value = false;
            for (size_t k = 0; k < matrixCols(a); ++k) {
                if (a[i][k] != 0 && b[k][j] != 0) {
                    value = true;
                    break;
                }
            }
            result[i][j] = value ? 1 : 0;
        }
    }
    return result;
}

Matrix booleanJoin(const Matrix& a, const Matrix& b) {
    if (!isRectangular(a) || !isRectangular(b)
        || matrixRows(a) != matrixRows(b) || matrixCols(a) != matrixCols(b)) {
        throw invalid_argument("Boolean join requires equal rectangular dimensions");
    }
    Matrix result = zeroMatrix(matrixRows(a), matrixCols(a));
    for (size_t i = 0; i < matrixRows(a); ++i) {
        for (size_t j = 0; j < matrixCols(a); ++j) {
            result[i][j] = (a[i][j] != 0 || b[i][j] != 0) ? 1 : 0;
        }
    }
    return result;
}

Matrix booleanMeet(const Matrix& a, const Matrix& b) {
    if (!isRectangular(a) || !isRectangular(b)
        || matrixRows(a) != matrixRows(b) || matrixCols(a) != matrixCols(b)) {
        throw invalid_argument("Boolean meet requires equal rectangular dimensions");
    }
    Matrix result = zeroMatrix(matrixRows(a), matrixCols(a));
    for (size_t i = 0; i < matrixRows(a); ++i) {
        for (size_t j = 0; j < matrixCols(a); ++j) {
            result[i][j] = (a[i][j] != 0 && b[i][j] != 0) ? 1 : 0;
        }
    }
    return result;
}

Matrix booleanPower(const Matrix& a, int exponent) {
    if (!isRectangular(a) || matrixRows(a) != matrixCols(a)) {
        throw invalid_argument("Boolean power requires a square matrix");
    }
    if (exponent < 1) {
        throw invalid_argument("Boolean power exponent must be at least 1");
    }
    Matrix result = a;
    for (int power = 1; power < exponent; ++power) {
        result = booleanProduct(result, a);
    }
    return result;
}

void checkMatrix(const string& label, const Matrix& actual,
                 const Matrix& expected, bool& allPass) {
    bool ok = equalMatrices(actual, expected);
    cout << "  " << label << " = ";
    printMatrix(actual);
    cout << " -> " << (ok ? "PASS" : "FAIL");
    if (!ok) {
        cout << " (expected ";
        printMatrix(expected);
        cout << ")";
    }
    cout << '\n';
    allPass = allPass && ok;
}

// ---------------------------------------------------------------------------
// Main
// ---------------------------------------------------------------------------
int main() {
    bool allPass = true;

    // -----------------------------------------------------------------------
    // Activity 1: Functions
    // -----------------------------------------------------------------------
    heading(1, "Functions");

    const IntSet fDomain = {1, 2, 3};
    const IntSet fCodomain = {2, 4, 6};
    const Mapping f = {{1, 2}, {2, 4}, {3, 6}};

    describeFunction("f: {1,2,3} -> {2,4,6}", f, fDomain, fCodomain, allPass);

    const Mapping fInverseRange = inverseOnRange(f, fDomain, fCodomain);
    const Mapping fInverseCodomain = inverseOnCodomain(f, fDomain, fCodomain);
    cout << "  Inverse on range    = " << mappingText(fInverseRange) << '\n';
    cout << "  Inverse on codomain = " << mappingText(fInverseCodomain) << '\n';
    checkBool("inverse on range/{codomain} equals {2->1,4->2,6->3}",
              fInverseRange == Mapping{{2, 1}, {4, 2}, {6, 3}}, allPass);
    checkBool("inverse on codomain matches inverse on range",
              fInverseCodomain == fInverseRange, allPass);

    // Contrast: noninjective mapping, and a larger codomain.
    const Mapping g = {{1, 2}, {2, 4}, {3, 4}};
    const IntSet gCodomain = {2, 4, 6};
    describeFunction("g: {1,2,3} -> {2,4,6} (noninjective contrast)",
                     g, fDomain, gCodomain, allPass);

    const Mapping h = {{1, 2}, {2, 4}, {3, 4}};
    const IntSet hCodomain = {2, 4};
    describeFunction("h: {1,2,3} -> {2,4} (surjective, not injective)",
                     h, fDomain, hCodomain, allPass);

    const IntSet largerCodomain = {2, 4, 6, 8};
    describeFunction("f: {1,2,3} -> {2,4,6,8} (injective, not surjective)",
                     f, fDomain, largerCodomain, allPass);

    // Composition and identity.
    const Mapping outer = {{2, 3}, {4, 5}, {6, 7}};
    checkBool("composition (outer o f) domains are compatible",
              isCompositionCompatible(f, outer), allPass);
    const Mapping composite = compose(f, outer);
    cout << "  Let outer = {2->3, 4->5, 6->7}; outer o f = "
         << mappingText(composite) << '\n';
    checkBool("outer o f = {1->3, 2->5, 3->7}",
              composite == Mapping{{1, 3}, {2, 5}, {3, 7}}, allPass);

    const Mapping identityOnDomain = identityMap(fDomain);
    const Mapping identityOnCodomain = identityMap(fCodomain);
    checkBool("f o id_domain = f",
              compose(identityOnDomain, f) == f, allPass);
    checkBool("id_codomain o f = f",
              compose(f, identityOnCodomain) == f, allPass);

    const IntSet subsetInput = {1, 2};
    const IntSet image = imageOfSubset(f, subsetInput);
    cout << "  Image of " << setText(subsetInput) << " under f = "
         << setText(image) << '\n';
    checkBool("image of {1,2} under f is {2,4}",
              image == IntSet{2, 4}, allPass);

    // Floor and ceiling.
    const double x = -2.3;
    cout << "  floor(-2.3) = " << floor(x)
         << ", ceil(-2.3) = " << ceil(x) << '\n';
    checkBool("floor(-2.3) = -3", floor(x) == -3.0, allPass);
    checkBool("ceil(-2.3) = -2", ceil(x) == -2.0, allPass);

    cout << "  Note: a std::map stores at most one value per key, so it cannot\n";
    cout << "  represent a relation that assigns two outputs to one input.\n";

    // -----------------------------------------------------------------------
    // Activity 2: Sequences
    // -----------------------------------------------------------------------
    heading(2, "Sequences");

    const int termCount = 6;
    vector<long long> arithmeticTerms;
    vector<long long> geometricTerms;
    for (int n = 0; n < termCount; ++n) {
        arithmeticTerms.push_back(arithmeticTerm(n));
        geometricTerms.push_back(geometricTermPowerOfTwo(n));
    }
    const vector<long long> fibonacci = fibonacciTerms(termCount);

    cout << "  n | 2+3n | 2^n | F_n\n";
    cout << "  ---------------------\n";
    for (int n = 0; n < termCount; ++n) {
        cout << "  " << n << " | " << arithmeticTerms[n]
             << " | " << geometricTerms[n]
             << " | " << fibonacci[n] << '\n';
    }

    cout << "\n  Arithmetic sequence: " << sequenceText(arithmeticTerms) << '\n';
    cout << "  Geometric sequence:  " << sequenceText(geometricTerms) << '\n';
    cout << "  Fibonacci sequence:  " << sequenceText(fibonacci) << '\n';

    checkBool("arithmetic first six terms = 2,5,8,11,14,17",
              arithmeticTerms == vector<long long>{2, 5, 8, 11, 14, 17},
              allPass);
    checkBool("geometric first six terms = 1,2,4,8,16,32",
              geometricTerms == vector<long long>{1, 2, 4, 8, 16, 32},
              allPass);
    checkBool("Fibonacci first six terms = 0,1,1,2,3,5",
              fibonacci == vector<long long>{0, 1, 1, 2, 3, 5}, allPass);

    cout << "  Note: explicit formulas compute a_n directly from n; recursive\n";
    cout << "  definitions build a_n from earlier terms (as in Fibonacci).\n";
    cout << "  Fixed-width integers overflow for large n (signed overflow is UB).\n";

    // -----------------------------------------------------------------------
    // Activity 3: Summations
    // -----------------------------------------------------------------------
    heading(3, "Summations");
    const int n = 5;
    cout << "Comparing loop accumulation with closed forms for n = " << n << ":\n";

    checkSummation("sum k, k=1..n",
                   sumK(n), closedSumK(n), 15, allPass);
    checkSummation("sum k^2, k=1..n",
                   sumK2(n), closedSumK2(n), 55, allPass);
    checkSummation("sum k^3, k=1..n",
                   sumK3(n), closedSumK3(n), 225, allPass);
    checkSummation("sum 2^k, k=0..n-1",
                   sumPowersOfTwo(n), closedSumPowersOfTwo(n), 31, allPass);
    checkSummation("sum (2k+3), k=1..n",
                   sum2kPlus3(n), closedSum2kPlus3(n), 45, allPass);

    checkSummation("sum 2^k, k=0..0-1 (empty sum n=0)",
                   sumPowersOfTwo(0), closedSumPowersOfTwo(0), 0, allPass);

    cout << "\nGeneral geometric sum sum_{k=0}^{n-1} r^k:\n";
    const long long geometricR2Loop = geometricSumLoop(2, n);
    const long long geometricR2Closed = geometricSumClosed(2, n);
    const long long geometricR1Loop = geometricSumLoop(1, n);
    const long long geometricR1Closed = geometricSumClosed(1, n);
    cout << "  r=2, n=5: loop = " << geometricR2Loop
         << ", closed (r^n-1)/(r-1) = " << geometricR2Closed << '\n';
    cout << "  r=1, n=5: loop = " << geometricR1Loop
         << ", closed n = " << geometricR1Closed << '\n';
    checkBool("geometric sum r=2, n=5 equals 31",
              geometricR2Loop == 31 && geometricR2Closed == 31, allPass);
    checkBool("geometric sum r=1, n=5 equals 5",
              geometricR1Loop == 5 && geometricR1Closed == 5, allPass);

    cout << "  Linearity: sum(c*a_k + b_k) = c*sum(a_k) + sum(b_k).\n";
    cout << "  A sum can be split at an index, and changing indices shifts bounds.\n";

    // -----------------------------------------------------------------------
    // Activity 4: Matrices
    // -----------------------------------------------------------------------
    heading(4, "Matrices");

    const Matrix A = {{1, 2}, {3, 4}};
    const Matrix B = {{2, 0}, {1, 2}};
    const Matrix C = {{1, 1}, {0, 2}};

    cout << "A = "; printMatrix(A);
    cout << "\nB = "; printMatrix(B);
    cout << "\nC = "; printMatrix(C);
    cout << '\n';

    checkBool("A, B, C are rectangular 2x2 matrices",
              isRectangular(A) && isRectangular(B) && isRectangular(C)
              && matrixRows(A) == 2 && matrixCols(A) == 2,
              allPass);
    checkBool("jagged matrix fails rectangular validation",
              !isRectangular(Matrix{{1, 2}, {3}}), allPass);

    bool rejectedIncompatibleDimensions = false;
    try {
        Matrix bad = {{1, 2, 3}};
        (void)multiplyMatrices(A, bad);
    } catch (const invalid_argument&) {
        rejectedIncompatibleDimensions = true;
    }
    checkBool("multiplication rejects incompatible dimensions",
              rejectedIncompatibleDimensions, allPass);

    const Matrix sumAB = addMatrices(A, B);
    const Matrix productAB = multiplyMatrices(A, B);
    const Matrix productBA = multiplyMatrices(B, A);

    cout << "\nResults:\n";
    checkMatrix("A + B", sumAB, Matrix{{3, 2}, {4, 6}}, allPass);
    checkMatrix("A * B", productAB, Matrix{{4, 4}, {10, 8}}, allPass);
    checkMatrix("B * A", productBA, Matrix{{2, 4}, {7, 10}}, allPass);

    cout << "\nMatrix properties:\n";
    checkBool("A + B = B + A",
              equalMatrices(addMatrices(A, B), addMatrices(B, A)), allPass);
    checkBool("(A + B) + C = A + (B + C)",
              equalMatrices(addMatrices(addMatrices(A, B), C),
                            addMatrices(A, addMatrices(B, C))), allPass);

    const Matrix zero = zeroMatrix(2, 2);
    const Matrix identity = identityMatrix(2);
    checkBool("A + 0 = A",
              equalMatrices(addMatrices(A, zero), A), allPass);
    checkMatrix("A * I", multiplyMatrices(A, identity), A, allPass);
    checkMatrix("I * A", multiplyMatrices(identity, A), A, allPass);

    checkBool("(A * B) * C = A * (B * C)",
              equalMatrices(multiplyMatrices(productAB, C),
                            multiplyMatrices(A, multiplyMatrices(B, C))),
              allPass);
    checkBool("A * (B + C) = A*B + A*C",
              equalMatrices(multiplyMatrices(A, addMatrices(B, C)),
                            addMatrices(productAB, multiplyMatrices(A, C))),
              allPass);
    checkBool("(A + B) * C = A*C + B*C",
              equalMatrices(multiplyMatrices(addMatrices(A, B), C),
                            addMatrices(multiplyMatrices(A, C),
                                        multiplyMatrices(B, C))),
              allPass);
    checkBool("A*B != B*A (ordinary multiplication is not commutative)",
              !equalMatrices(productAB, productBA), allPass);

    checkBool("(A^T)^T = A",
              equalMatrices(transpose(transpose(A)), A), allPass);
    checkBool("(A*B)^T = B^T * A^T",
              equalMatrices(transpose(productAB),
                            multiplyMatrices(transpose(B), transpose(A))),
              allPass);

    const Matrix zeroOneA = {{1, 1}, {0, 1}};
    const Matrix zeroOneB = {{1, 0}, {1, 1}};
    const Matrix ordinaryZeroOne = multiplyMatrices(zeroOneA, zeroOneB);
    const Matrix booleanProd = booleanProduct(zeroOneA, zeroOneB);
    const Matrix booleanJoinAB = booleanJoin(zeroOneA, zeroOneB);
    const Matrix booleanMeetAB = booleanMeet(zeroOneA, zeroOneB);

    cout << "\nZero-one matrices and Boolean operations:\n";
    cout << "  A01 = "; printMatrix(zeroOneA);
    cout << "\n  B01 = "; printMatrix(zeroOneB);
    cout << '\n';
    checkMatrix("ordinary A01 * B01", ordinaryZeroOne,
                Matrix{{2, 1}, {1, 1}}, allPass);
    checkMatrix("Boolean A01 (dot) B01", booleanProd,
                Matrix{{1, 1}, {1, 1}}, allPass);
    checkBool("ordinary and Boolean products differ for these zero-one matrices",
              !equalMatrices(ordinaryZeroOne, booleanProd), allPass);
    checkMatrix("Boolean join A01 v B01", booleanJoinAB,
                Matrix{{1, 1}, {1, 1}}, allPass);
    checkMatrix("Boolean meet A01 ^ B01", booleanMeetAB,
                Matrix{{1, 0}, {0, 1}}, allPass);
    checkMatrix("Boolean power B01^(2)", booleanPower(zeroOneB, 2),
                booleanProduct(zeroOneB, zeroOneB), allPass);

    cout << "\nIndexing and extension notes:\n";
    cout << "  C++ a[i][j] is the mathematical entry a_(i+1,j+1) (zero-based vs one-based).\n";
    cout << "  Ordinary multiplication uses sums of products; Boolean multiplication\n";
    cout << "  uses OR over ANDs (for zero-one matrices). Boolean join is elementwise\n";
    cout << "  OR, Boolean meet is elementwise AND, and Boolean powers repeat the\n";
    cout << "  Boolean product; ordinary matrix powers repeat ordinary multiplication.\n";

    // -----------------------------------------------------------------------
    // Self-study exercise notes:
    // - Construct injective-not-surjective and surjective-not-injective functions.
    // - Generate 10 geometric terms (ratio 3) and 10 Fibonacci terms.
    // - Verify summation formulas for n = 1..20 and check n = 0 empty sums.
    // - Multiply a 2x3 matrix by a 3x2 matrix and check one entry by hand.
    // -----------------------------------------------------------------------

    cout << "\n" << (allPass ? "All checks passed." : "Some checks FAILED.") << '\n';
    return allPass ? 0 : 1;
}

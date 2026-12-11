#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <functional>
using namespace std;

// Activity 3 --- Compound propositions with three variables.
// Builds all eight assignments with loops, prints the intermediate columns,
// and classifies the compound expressions as contingencies.

char tf(bool x) { return x ? 'T' : 'F'; }
bool implies(bool p, bool q) { return !p || q; }

using BoolFn = function<bool(const vector<bool>&)>;

void classify(const string& expr,
              const vector<string>& vars,
              const BoolFn& f) {
    const int n = static_cast<int>(vars.size());
    cout << "  " << expr << '\n';
    for (const string& v : vars) cout << setw(3) << v;
    cout << setw(6) << "Value" << '\n';

    bool anyTrue = false;
    bool anyFalse = false;
    for (int mask = (1 << n) - 1; mask >= 0; --mask) {
        vector<bool> a(n);
        for (int i = 0; i < n; ++i)
            a[i] = ((mask >> (n - 1 - i)) & 1) != 0;

        bool value = f(a);
        anyTrue = anyTrue || value;
        anyFalse = anyFalse || !value;
        for (int i = 0; i < n; ++i) cout << setw(3) << tf(a[i]);
        cout << setw(6) << tf(value) << '\n';
    }

    cout << "  Any true row: " << tf(anyTrue)
         << ", any false row: " << tf(anyFalse) << '\n';
    cout << "  Classification: ";
    if (anyTrue && !anyFalse) cout << "tautology";
    else if (!anyTrue && anyFalse) cout << "contradiction";
    else cout << "contingency";
    cout << "\n\n";
}

int main() {
    cout << "Activity 3 --- Compound propositions\n";
    cout << "====================================\n";

    cout << setw(3) << "p" << setw(3) << "q" << setw(3) << "r"
         << setw(12) << "p AND q"
         << setw(10) << "NOT r"
         << setw(28) << "(p AND q) OR NOT r"
         << setw(18) << "(p AND q)->r" << '\n';

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool r : {true, false}) {
                bool first = (p && q) || !r;
                bool third = implies(p && q, r);
                cout << setw(3) << tf(p) << setw(3) << tf(q)
                     << setw(3) << tf(r)
                     << setw(12) << tf(p && q)
                     << setw(10) << tf(!r)
                     << setw(28) << tf(first)
                     << setw(18) << tf(third) << '\n';
            }
        }
    }
    cout << '\n';

    classify("(p AND q) OR NOT r", {"p", "q", "r"},
             [](const vector<bool>& a) { return (a[0] && a[1]) || !a[2]; });
    classify("(p AND q) -> r", {"p", "q", "r"},
             [](const vector<bool>& a) { return implies(a[0] && a[1], a[2]); });

    return 0;
}

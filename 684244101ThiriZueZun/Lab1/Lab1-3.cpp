#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <functional>
using namespace std;

// Activity 4 --- Logical equivalences.
// For every law listed in the lab, print the truth table for the two sides
// (LHS and RHS), all assignments in T-first order, and an exhaustive check
// that the two expressions agree on every row.

char tf(bool x) { return x ? 'T' : 'F'; }
bool implies(bool p, bool q) { return !p || q; }
bool biconditional(bool p, bool q) { return p == q; }

using BoolFn = function<bool(const vector<bool>&)>;

void lawTable(const string& formula,
              const vector<string>& vars,
              const BoolFn& lhs,
              const BoolFn& rhs) {
    const int n = static_cast<int>(vars.size());
    cout << "  " << formula << '\n';

    for (const string& v : vars) cout << setw(3) << v;
    cout << setw(6) << "LHS" << setw(6) << "RHS" << setw(7) << "Equal" << '\n';

    bool allEqual = true;
    for (int mask = (1 << n) - 1; mask >= 0; --mask) {
        vector<bool> a(n);
        for (int i = 0; i < n; ++i)
            a[i] = ((mask >> (n - 1 - i)) & 1) != 0;

        bool l = lhs(a);
        bool r = rhs(a);
        for (int i = 0; i < n; ++i) cout << setw(3) << tf(a[i]);
        cout << setw(6) << tf(l) << setw(6) << tf(r)
             << setw(7) << tf(l == r) << '\n';
        allEqual = allEqual && (l == r);
    }
    cout << "  Equivalent: " << tf(allEqual) << "\n\n";
}

int main() {
    cout << "Activity 4 --- Logical equivalences\n";
    cout << "====================================\n\n";

    // Identity
    lawTable("Identity: p AND T == p", {"p"},
             [](const vector<bool>& a) { return a[0] && true; },
             [](const vector<bool>& a) { return a[0]; });
    lawTable("Identity: p OR F == p", {"p"},
             [](const vector<bool>& a) { return a[0] || false; },
             [](const vector<bool>& a) { return a[0]; });

    // Domination
    lawTable("Domination: p OR T == T", {"p"},
             [](const vector<bool>& a) { return a[0] || true; },
             [](const vector<bool>&) { return true; });
    lawTable("Domination: p AND F == F", {"p"},
             [](const vector<bool>& a) { return a[0] && false; },
             [](const vector<bool>&) { return false; });

    // Idempotent
    lawTable("Idempotent: p AND p == p", {"p"},
             [](const vector<bool>& a) { return a[0] && a[0]; },
             [](const vector<bool>& a) { return a[0]; });
    lawTable("Idempotent: p OR p == p", {"p"},
             [](const vector<bool>& a) { return a[0] || a[0]; },
             [](const vector<bool>& a) { return a[0]; });

    // Double negation
    lawTable("Double negation: NOT(NOT p) == p", {"p"},
             [](const vector<bool>& a) { return !(!a[0]); },
             [](const vector<bool>& a) { return a[0]; });

    // Commutative
    lawTable("Commutative: p AND q == q AND p", {"p", "q"},
             [](const vector<bool>& a) { return a[0] && a[1]; },
             [](const vector<bool>& a) { return a[1] && a[0]; });
    lawTable("Commutative: p OR q == q OR p", {"p", "q"},
             [](const vector<bool>& a) { return a[0] || a[1]; },
             [](const vector<bool>& a) { return a[1] || a[0]; });

    // Associative (three variables)
    lawTable("Associative: p AND (q AND r) == (p AND q) AND r",
             {"p", "q", "r"},
             [](const vector<bool>& a) { return a[0] && (a[1] && a[2]); },
             [](const vector<bool>& a) { return (a[0] && a[1]) && a[2]; });
    lawTable("Associative: p OR (q OR r) == (p OR q) OR r",
             {"p", "q", "r"},
             [](const vector<bool>& a) { return a[0] || (a[1] || a[2]); },
             [](const vector<bool>& a) { return (a[0] || a[1]) || a[2]; });

    // Distributive (three variables)
    lawTable("Distributive: p AND (q OR r) == (p AND q) OR (p AND r)",
             {"p", "q", "r"},
             [](const vector<bool>& a) { return a[0] && (a[1] || a[2]); },
             [](const vector<bool>& a) {
                 return (a[0] && a[1]) || (a[0] && a[2]);
             });
    lawTable("Distributive: p OR (q AND r) == (p OR q) AND (p OR r)",
             {"p", "q", "r"},
             [](const vector<bool>& a) { return a[0] || (a[1] && a[2]); },
             [](const vector<bool>& a) {
                 return (a[0] || a[1]) && (a[0] || a[2]);
             });

    // De Morgan
    lawTable("De Morgan: NOT(p AND q) == NOT p OR NOT q", {"p", "q"},
             [](const vector<bool>& a) { return !(a[0] && a[1]); },
             [](const vector<bool>& a) { return !a[0] || !a[1]; });
    lawTable("De Morgan: NOT(p OR q) == NOT p AND NOT q", {"p", "q"},
             [](const vector<bool>& a) { return !(a[0] || a[1]); },
             [](const vector<bool>& a) { return !a[0] && !a[1]; });

    // Absorption
    lawTable("Absorption: p OR (p AND q) == p", {"p", "q"},
             [](const vector<bool>& a) { return a[0] || (a[0] && a[1]); },
             [](const vector<bool>& a) { return a[0]; });
    lawTable("Absorption: p AND (p OR q) == p", {"p", "q"},
             [](const vector<bool>& a) { return a[0] && (a[0] || a[1]); },
             [](const vector<bool>& a) { return a[0]; });

    // Negation
    lawTable("Negation: p OR NOT p == T", {"p"},
             [](const vector<bool>& a) { return a[0] || !a[0]; },
             [](const vector<bool>&) { return true; });
    lawTable("Negation: p AND NOT p == F", {"p"},
             [](const vector<bool>& a) { return a[0] && !a[0]; },
             [](const vector<bool>&) { return false; });

    // Implication
    lawTable("Implication: p -> q == NOT p OR q", {"p", "q"},
             [](const vector<bool>& a) { return implies(a[0], a[1]); },
             [](const vector<bool>& a) { return !a[0] || a[1]; });
    lawTable("Implication: NOT(p -> q) == p AND NOT q", {"p", "q"},
             [](const vector<bool>& a) { return !implies(a[0], a[1]); },
             [](const vector<bool>& a) { return a[0] && !a[1]; });

    // Contraposition
    lawTable("Contraposition: p -> q == NOT q -> NOT p", {"p", "q"},
             [](const vector<bool>& a) { return implies(a[0], a[1]); },
             [](const vector<bool>& a) { return implies(!a[1], !a[0]); });

    // Biconditional
    lawTable("Biconditional: p <-> q == (p -> q) AND (q -> p)", {"p", "q"},
             [](const vector<bool>& a) { return biconditional(a[0], a[1]); },
             [](const vector<bool>& a) {
                 return implies(a[0], a[1]) && implies(a[1], a[0]);
             });
    lawTable("Biconditional: p <-> q == (p AND q) OR (NOT p AND NOT q)",
             {"p", "q"},
             [](const vector<bool>& a) { return biconditional(a[0], a[1]); },
             [](const vector<bool>& a) {
                 return (a[0] && a[1]) || (!a[0] && !a[1]);
             });

    // XOR
    lawTable("XOR: p XOR q == (p OR q) AND NOT(p AND q)", {"p", "q"},
             [](const vector<bool>& a) { return a[0] != a[1]; },
             [](const vector<bool>& a) {
                 return (a[0] || a[1]) && !(a[0] && a[1]);
             });
    lawTable("XOR: p XOR q == NOT(p <-> q)", {"p", "q"},
             [](const vector<bool>& a) { return a[0] != a[1]; },
             [](const vector<bool>& a) { return !biconditional(a[0], a[1]); });

    return 0;
}

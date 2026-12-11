#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <functional>
using namespace std;

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------
char tf(bool x) { return x ? 'T' : 'F'; }
bool implies(bool p, bool q) { return !p || q; }
bool biconditional(bool p, bool q) { return p == q; }

void heading(int number, const string& title) {
    cout << "\n============================================================\n";
    cout << "Activity " << number << " --- " << title << '\n';
    cout << "============================================================\n";
}

using BoolFn = function<bool(const vector<bool>&)>;

// Print a truth table for LHS vs RHS over the given variables, T-first,
// and report whether the two expressions agree on every row.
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

// Print a truth table for one expression and classify it as a tautology,
// a contradiction, or a contingency based on ALL rows.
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

// ---------------------------------------------------------------------------
// Activity 1 --- Fundamental connectives
// ---------------------------------------------------------------------------
void activity1() {
    heading(1, "Fundamental connectives");

    const vector<string> headers = {"p", "q", "!p", "!q", "AND", "OR",
                                    "XOR", "p->q", "p<->q", "NAND", "NOR"};
    for (const string& h : headers) cout << setw(8) << h;
    cout << '\n';

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            vector<bool> row = {
                p, q, !p, !q,
                p && q,
                p || q,
                p != q,
                implies(p, q),
                biconditional(p, q),
                !(p && q),
                !(p || q)
            };
            for (bool value : row) cout << setw(8) << tf(value);
            cout << '\n';
        }
    }
}

// ---------------------------------------------------------------------------
// Activity 2 --- Conditional variants
// ---------------------------------------------------------------------------
void activity2() {
    heading(2, "Conditional variants");

    cout << setw(3) << "p" << setw(3) << "q"
         << setw(10) << "p->q"
         << setw(10) << "converse"
         << setw(10) << "inverse"
         << setw(16) << "contrapositive" << '\n';

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            cout << setw(3) << tf(p) << setw(3) << tf(q)
                 << setw(10) << tf(implies(p, q))
                 << setw(10) << tf(implies(q, p))
                 << setw(10) << tf(implies(!p, !q))
                 << setw(16) << tf(implies(!q, !p)) << '\n';
        }
    }
    cout << "\n  Conditional and contrapositive agree; "
            "converse and inverse agree.\n";
}

// ---------------------------------------------------------------------------
// Activity 3 --- Compound propositions with three variables
// ---------------------------------------------------------------------------
void activity3() {
    heading(3, "Compound propositions");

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
}

// ---------------------------------------------------------------------------
// Activity 4 --- Logical equivalences
// ---------------------------------------------------------------------------
void activity4() {
    heading(4, "Logical equivalences");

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
}

// ---------------------------------------------------------------------------
// Activity 5 --- Classification
// ---------------------------------------------------------------------------
void activity5() {
    heading(5, "Classification and assessment");

    classify("p OR NOT p", {"p"},
             [](const vector<bool>& a) { return a[0] || !a[0]; });
    classify("p AND NOT p", {"p"},
             [](const vector<bool>& a) { return a[0] && !a[0]; });
    classify("p AND q", {"p", "q"},
             [](const vector<bool>& a) { return a[0] && a[1]; });
}

int main() {
    activity1();
    activity2();
    activity3();
    activity4();
    activity5();
    cout << "\nAll activities completed.\n";
    return 0;
}

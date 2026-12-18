// Lab 2-1: Sets, Set Operations, and Cardinality
// Discrete Mathematics, Chapter 2 (Rosen, 8th ed.)
// Build: g++ -std=c++17 -Wall -Wextra -pedantic Lab2-1.cpp -o Lab2-1

#include <algorithm>
#include <iostream>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace std;

using IntSet = set<int>;

// ---------------------------------------------------------------------------
// Printing and basic set helpers
// ---------------------------------------------------------------------------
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

void printSet(const string& label, const IntSet& s) {
    cout << label << " = " << setText(s) << '\n';
}

// std::set stores elements in sorted order and ignores duplicates.
bool isSubset(const IntSet& a, const IntSet& b) {
    return includes(b.begin(), b.end(), a.begin(), a.end());
}

bool isProperSubset(const IntSet& a, const IntSet& b) {
    return isSubset(a, b) && a != b;
}

IntSet setUnion(const IntSet& a, const IntSet& b) {
    IntSet result = a;
    result.insert(b.begin(), b.end());
    return result;
}

IntSet setIntersection(const IntSet& a, const IntSet& b) {
    IntSet result;
    for (int x : a) {
        if (b.count(x) > 0) result.insert(x);
    }
    return result;
}

IntSet setDifference(const IntSet& a, const IntSet& b) {
    IntSet result;
    for (int x : a) {
        if (b.count(x) == 0) result.insert(x);
    }
    return result;
}

// Complement is always relative to the explicitly supplied universe.
IntSet complement(const IntSet& universe, const IntSet& a) {
    IntSet result;
    for (int x : universe) {
        if (a.count(x) == 0) result.insert(x);
    }
    return result;
}

IntSet symmetricDifference(const IntSet& a, const IntSet& b) {
    return setUnion(setDifference(a, b), setDifference(b, a));
}

// Power set of a finite set. Limited to at most 16 elements to avoid
// accidentally generating 2^17 or more subsets.
vector<IntSet> powerSet(const IntSet& s) {
    if (s.size() > 16) {
        throw invalid_argument("powerSet limited to sets with at most 16 elements");
    }
    vector<IntSet> result(1);  // Start with the empty set.
    for (int x : s) {
        size_t currentCount = result.size();
        for (size_t i = 0; i < currentCount; ++i) {
            IntSet withX = result[i];
            withX.insert(x);
            result.push_back(withX);
        }
    }
    return result;
}

vector<pair<int, int>> cartesianProduct(const IntSet& a, const IntSet& b) {
    vector<pair<int, int>> result;
    for (int x : a) {
        for (int y : b) {
            result.emplace_back(x, y);
        }
    }
    return result;
}

// ---------------------------------------------------------------------------
// Check helpers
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

void checkSet(const string& label, const IntSet& actual,
              const IntSet& expected, bool& allPass) {
    bool ok = (actual == expected);
    cout << "  " << label << ": " << (ok ? "PASS" : "FAIL");
    if (!ok) {
        cout << " (actual=" << setText(actual)
             << ", expected=" << setText(expected) << ")";
    }
    cout << '\n';
    allPass = allPass && ok;
}

void checkSize(const string& label, size_t actual,
               size_t expected, bool& allPass) {
    bool ok = (actual == expected);
    cout << "  " << label << ": " << actual
         << " (expected " << expected << ") "
         << (ok ? "PASS" : "FAIL") << '\n';
    allPass = allPass && ok;
}

int main() {
    bool allPass = true;

    const IntSet universe = {1, 2, 3, 4, 5, 6};
    const IntSet A = {1, 2, 3};
    const IntSet B = {3, 4, 5};
    const IntSet C = {2, 4, 6};

    // -----------------------------------------------------------------------
    // Activity 1: Sets and representations
    // Roster notation: U = {1,2,3,4,5,6}.
    // Set-builder notation: A = {x in U : x <= 3}.
    // std::set keeps elements sorted and unique.
    // -----------------------------------------------------------------------
    heading(1, "Sets and representations");

    printSet("U", universe);
    printSet("A", A);
    printSet("B", B);
    printSet("C", C);

    cout << "\nMembership, equality, empty set, subset and proper subset:\n";
    checkBool("2 is in A", A.count(2) == 1, allPass);
    checkBool("4 is not in A", A.count(4) == 0, allPass);

    const IntSet emptySet;
    printSet("Empty set", emptySet);
    checkBool("empty set has size 0", emptySet.size() == 0 && emptySet.empty(), allPass);

    const IntSet AWithDuplicates = {3, 1, 2, 2, 1};
    printSet("A with duplicate input values", AWithDuplicates);
    checkBool("std::set removes duplicates: A == {3,1,2,2,1}", A == AWithDuplicates, allPass);

    const IntSet subsetCandidate = {1, 2};
    printSet("Subset candidate S", subsetCandidate);
    checkBool("S is a subset of A", isSubset(subsetCandidate, A), allPass);
    checkBool("S is a proper subset of A", isProperSubset(subsetCandidate, A), allPass);
    checkBool("A is a subset of A", isSubset(A, A), allPass);
    checkBool("A is not a proper subset of A", !isProperSubset(A, A), allPass);
    checkBool("{1,4} is not a subset of A", !isSubset(IntSet{1, 4}, A), allPass);
    checkBool("includes(A, A) is true", includes(A.begin(), A.end(), A.begin(), A.end()), allPass);

    cout << "\nPower set of A = {1,2,3}:\n";
    const vector<IntSet> pA = powerSet(A);
    cout << "  |P(A)| = " << pA.size() << '\n';
    for (size_t i = 0; i < pA.size(); ++i) {
        cout << "  P(A)[" << i << "] = " << setText(pA[i]) << '\n';
    }
    checkBool("|P(A)| = 2^|A| = 8", pA.size() == 8, allPass);

    cout << "\nCartesian product A x B:\n";
    const vector<pair<int, int>> axb = cartesianProduct(A, B);
    cout << "  A x B = {";
    for (size_t i = 0; i < axb.size(); ++i) {
        if (i > 0) cout << ", ";
        cout << "(" << axb[i].first << "," << axb[i].second << ")";
    }
    cout << "}\n";
    cout << "  |A x B| = " << axb.size() << '\n';
    checkBool("|A x B| = |A|*|B| = 9", axb.size() == 9, allPass);

    // -----------------------------------------------------------------------
    // Activity 2: Set operations and identities
    // All complements are relative to U = {1,2,3,4,5,6}.
    // -----------------------------------------------------------------------
    heading(2, "Set operations and identities");
    cout << "Using U = " << setText(universe)
         << ", A = " << setText(A)
         << ", B = " << setText(B)
         << ", C = " << setText(C) << "\n\n";

    const IntSet unionAB = setUnion(A, B);
    const IntSet intersectionAB = setIntersection(A, B);
    const IntSet differenceAB = setDifference(A, B);
    const IntSet complementA = complement(universe, A);
    const IntSet symmetricDiffAB = symmetricDifference(A, B);

    printSet("Union A U B", unionAB);
    printSet("Intersection A n B", intersectionAB);
    printSet("Difference A - B", differenceAB);
    printSet("Complement A^c (relative to U)", complementA);
    printSet("Symmetric difference A triangle B", symmetricDiffAB);

    cout << "\nChecks for the basic operations:\n";
    checkSet("A U B = {1,2,3,4,5}", unionAB, IntSet{1, 2, 3, 4, 5}, allPass);
    checkSet("A n B = {3}", intersectionAB, IntSet{3}, allPass);
    checkSet("A - B = {1,2}", differenceAB, IntSet{1, 2}, allPass);
    checkSet("A^c = {4,5,6}", complementA, IntSet{4, 5, 6}, allPass);
    checkSet("A triangle B = {1,2,4,5}", symmetricDiffAB, IntSet{1, 2, 4, 5}, allPass);

    cout << "\nVerifying set identities:\n";
    const IntSet none;

    checkSet("Identity: A U {} = A", setUnion(A, none), A, allPass);
    checkSet("Identity: A n U = A", setIntersection(A, universe), A, allPass);

    checkSet("Domination: A U U = U", setUnion(A, universe), universe, allPass);
    checkSet("Domination: A n {} = {}", setIntersection(A, none), none, allPass);

    checkSet("Idempotent: A U A = A", setUnion(A, A), A, allPass);
    checkSet("Idempotent: A n A = A", setIntersection(A, A), A, allPass);

    checkSet("Double complement: (A^c)^c = A",
             complement(universe, complement(universe, A)), A, allPass);

    checkSet("Commutative: A U B = B U A", setUnion(A, B), setUnion(B, A), allPass);
    checkSet("Commutative: A n B = B n A", setIntersection(A, B), setIntersection(B, A), allPass);

    checkSet("Associative: (A U B) U C = A U (B U C)",
             setUnion(setUnion(A, B), C), setUnion(A, setUnion(B, C)), allPass);
    checkSet("Associative: (A n B) n C = A n (B n C)",
             setIntersection(setIntersection(A, B), C),
             setIntersection(A, setIntersection(B, C)), allPass);

    checkSet("Distributive: A n (B U C) = (A n B) U (A n C)",
             setIntersection(A, setUnion(B, C)),
             setUnion(setIntersection(A, B), setIntersection(A, C)), allPass);
    checkSet("Distributive: A U (B n C) = (A U B) n (A U C)",
             setUnion(A, setIntersection(B, C)),
             setIntersection(setUnion(A, B), setUnion(A, C)), allPass);

    checkSet("De Morgan: (A U B)^c = A^c n B^c",
             complement(universe, setUnion(A, B)),
             setIntersection(complement(universe, A), complement(universe, B)), allPass);
    checkSet("De Morgan: (A n B)^c = A^c U B^c",
             complement(universe, setIntersection(A, B)),
             setUnion(complement(universe, A), complement(universe, B)), allPass);

    checkSet("Absorption: A U (A n B) = A",
             setUnion(A, setIntersection(A, B)), A, allPass);
    checkSet("Absorption: A n (A U B) = A",
             setIntersection(A, setUnion(A, B)), A, allPass);

    checkSet("Complement: A U A^c = U",
             setUnion(A, complement(universe, A)), universe, allPass);
    checkSet("Complement: A n A^c = {}",
             setIntersection(A, complement(universe, A)), none, allPass);

    checkSet("Difference: A - B = A n B^c",
             setDifference(A, B),
             setIntersection(A, complement(universe, B)), allPass);
    checkSet("Symmetric difference: A triangle B = (A - B) U (B - A)",
             symmetricDifference(A, B),
             setUnion(setDifference(A, B), setDifference(B, A)), allPass);

    // -----------------------------------------------------------------------
    // Activity 3: Cardinality
    // -----------------------------------------------------------------------
    heading(3, "Cardinality");

    const size_t sizeA = A.size();
    const size_t sizeB = B.size();
    const size_t sizeUnionAB = setUnion(A, B).size();
    const size_t sizeIntersectionAB = setIntersection(A, B).size();
    const size_t sizePowerA = powerSet(A).size();
    const size_t sizeCartesianAB = cartesianProduct(A, B).size();

    const size_t powerClosedForm = static_cast<size_t>(1u << sizeA);
    const size_t productClosedForm = sizeA * sizeB;
    const size_t inclusionExclusion = sizeA + sizeB - sizeIntersectionAB;

    cout << "|A| = " << sizeA << ", |B| = " << sizeB << '\n';
    cout << "Power set: |P(A)| = " << sizePowerA
         << ", 2^|A| = " << powerClosedForm << '\n';
    cout << "Cartesian product: |A x B| = " << sizeCartesianAB
         << ", |A|*|B| = " << productClosedForm << '\n';
    cout << "Union: |A U B| = " << sizeUnionAB
         << ", |A| + |B| - |A n B| = " << inclusionExclusion << '\n';

    checkSize("|P(A)| = 8", sizePowerA, 8, allPass);
    checkSize("|A x B| = 9", sizeCartesianAB, 9, allPass);
    checkSize("|A U B| = 5", sizeUnionAB, 5, allPass);
    checkBool("|P(A)| = 2^|A|", sizePowerA == powerClosedForm, allPass);
    checkBool("|A x B| = |A||B|",
              sizeCartesianAB == productClosedForm, allPass);
    checkBool("|A U B| = |A| + |B| - |A n B|",
              sizeUnionAB == inclusionExclusion, allPass);

    cout << "\nCardinality notes:\n";
    cout << "  Two finite sets have equal cardinality if a bijection exists between them.\n";
    cout << "  The natural numbers and even natural numbers are countably infinite:\n";
    cout << "    n -> 2n is a bijection from {1,2,3,...} to {2,4,6,...}.\n";
    cout << "  The real numbers are uncountably infinite (Cantor's diagonal argument).\n";
    cout << "  Finite program enumeration cannot establish infinite cardinality.\n";

    // -----------------------------------------------------------------------
    // Self-study exercise notes:
    // - Change A and B to disjoint sets, then make A empty, and predict results.
    // - Extend with generalized union/intersection; define the empty intersection as U.
    // - Testing De Morgan for every pair of subsets of {1,2,3} is still finite.
    // -----------------------------------------------------------------------

    cout << "\n" << (allPass ? "All checks passed." : "Some checks FAILED.") << '\n';
    return allPass ? 0 : 1;
}

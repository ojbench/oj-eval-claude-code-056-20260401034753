#include <iostream>
#include <set>
#include <vector>
#include <algorithm>
using namespace std;

// Interval structure
struct Interval {
    int l, r;

    bool operator<(const Interval& other) const {
        if (l != other.l) return l < other.l;
        return r < other.r;
    }
};

// Check if two intervals overlap
bool overlaps(const Interval& a, const Interval& b) {
    return !(a.r < b.l || b.r < a.l);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    set<Interval> intervals;

    for (int i = 0; i < n; i++) {
        char op;
        cin >> op;

        if (op == 'A') {
            int l, r;
            cin >> l >> r;

            Interval newInterval = {l, r};

            // Find all overlapping intervals
            vector<set<Interval>::iterator> toRemove;
            for (auto it = intervals.begin(); it != intervals.end(); ++it) {
                if (overlaps(*it, newInterval)) {
                    toRemove.push_back(it);
                }
            }

            // Remove overlapping intervals
            for (auto it : toRemove) {
                intervals.erase(it);
            }

            // Add the new interval
            intervals.insert(newInterval);

            // Output count of removed intervals
            cout << toRemove.size() << '\n';
        } else if (op == 'B') {
            cout << intervals.size() << '\n';
        }
    }

    return 0;
}

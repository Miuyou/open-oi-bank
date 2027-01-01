#include <bits/stdc++.h>
using namespace std;
int count_range(const vector<int> &a, int l, int r)
{
    auto first = lower_bound(a.begin(), a.end(), l);
    auto last = upper_bound(a.begin(), a.end(), r);
    return last - first;
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    vector<int> a(n), b(m), extra, need;
    for (int &x : a)
        cin >> x;
    for (int &x : b)
        cin >> x;
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    set_difference(a.begin(), a.end(), b.begin(), b.end(), back_inserter(extra));
    set_difference(b.begin(), b.end(), a.begin(), a.end(), back_inserter(need));
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        cout << max(count_range(extra, l, r), count_range(need, l, r)) << "\n";
    }
}

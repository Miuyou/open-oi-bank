#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, q, a, g = 0;
    cin >> n >> q >> a;
    for (int i = 2; i <= n; ++i)
    {
        int x;
        cin >> x;
        g = gcd(g, abs(x - a));
    }
    int v = g ? g : a;
    vector<int> d;
    for (int i = 1; i <= v / i; ++i)
    {
        if (v % i)
            continue;
        int j = v / i;
        if (!g || a % i)
            d.push_back(i);
        if (i != j && (!g || a % j))
            d.push_back(j);
    }
    sort(d.begin(), d.end());
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        int c = upper_bound(d.begin(), d.end(), r) - lower_bound(d.begin(), d.end(), l);
        cout << (g ? c : r - l + 1 - c) << "\n";
    }
}

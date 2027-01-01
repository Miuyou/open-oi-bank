#include <bits/stdc++.h>
using namespace std;
int a[200010];
int main()
{
    int n, g = 0, c = 0, len = INT_MAX;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        g = gcd(g, a[i]);
    }
    vector<pair<int, int>> f, b;
    for (int i = 1; i <= n; ++i)
    {
        c += a[i] == g;
        b.clear();
        b.push_back({a[i], 1});
        for (auto [d, l] : f)
        {
            d = gcd(d, a[i]);
            if (b.back().first != d)
                b.push_back({d, l + 1});
        }
        f.swap(b);
        if (f.back().first == g)
            len = min(len, f.back().second);
    }
    cout << (c ? n - c : n + len - 2);
}

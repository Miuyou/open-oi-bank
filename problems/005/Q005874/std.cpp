#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, last = 0, best = 0, cnt = 0;
    cin >> n;
    vector<pair<int, int>> a, b;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        b.clear();
        b.push_back({0, i});
        for (auto [g, l] : a)
        {
            g = gcd(g, abs(x - last));
            if (g == b.back().first)
                b.back().second = l;
            else
                b.push_back({g, l});
        }
        a.swap(b);
        last = x;
        int len = 1;
        for (auto [g, l] : a)
            if (g != 1)
                len = max(len, i - l + 1);
        if (len > best)
        {
            best = len;
            cnt = 0;
        }
        cnt += len == best;
    }
    cout << best << " " << cnt;
}

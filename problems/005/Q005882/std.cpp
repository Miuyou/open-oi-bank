#include <bits/stdc++.h>
using namespace std;
int a[400010], ans[200010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        a[i + n] = a[i];
    }
    vector<pair<int, int>> f, b;
    for (int i = 2 * n; i; --i)
    {
        b.clear();
        b.push_back({a[i], i});
        for (auto [g, r] : f)
        {
            g = gcd(a[i], g);
            if (g != b.back().first)
                b.push_back({g, r});
        }
        b.swap(f);
        if (i <= n)
            ans[i] = f.back().second - i;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", ans[i], i == n ? '\n' : ' ');
}

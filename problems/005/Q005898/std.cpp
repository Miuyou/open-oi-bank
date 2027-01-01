#include <bits/stdc++.h>
using namespace std;
int k;
int solve(int n)
{
    vector<int> d;
    for (int i = 1; i <= n / i; ++i)
        if (n % i == 0)
        {
            d.push_back(i);
            if (i * i != n)
                d.push_back(n / i);
        }
    sort(d.begin(), d.end());
    int m = d.size();
    vector<int> f(m, 1000);
    f[0] = 0;
    for (int i = 1; i < m; ++i)
        for (int j = 0; j < i; ++j)
            if (d[i] % d[j] == 0 && d[i] / d[j] <= k)
                f[i] = min(f[i], f[j] + 1);
    return f.back();
}
int main()
{
    int x, y;
    cin >> x >> y >> k;
    int g = gcd(x, y);
    int ans = solve(x / g) + solve(y / g);
    cout << (ans >= 1000 ? -1 : ans);
}

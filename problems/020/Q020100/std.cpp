#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
struct Step
{
    int digit, prev;
};
pair<string, int> solve(const string &a, const string &b, const string &c)
{
    int n = a.size();
    vector<array<Step, 2>> path(n);
    int rk[2] = {0, -1}, ways[2] = {1, 0};
    for (int i = n - 1; i >= 0; --i)
    {
        int best[2] = {20, 20}, cnt[2] = {0, 0};
        for (int t = 0; t < 2; ++t)
        {
            if (rk[t] < 0)
                continue;
            for (int x = 0; x <= 9; ++x)
            {
                if (a[i] != '?' && a[i] != '0' + x)
                    continue;
                for (int y = 0; y <= 9; ++y)
                {
                    if (b[i] != '?' && b[i] != '0' + y)
                        continue;
                    int d = x - y - t, k = d < 0;
                    if (k)
                        d += 10;
                    if (c[i] != '?' && c[i] != '0' + d)
                        continue;
                    int v = 2 * d + rk[t];
                    if (v < best[k])
                    {
                        best[k] = v;
                        cnt[k] = 0;
                        path[i][k] = {d, t};
                    }
                    if (v == best[k])
                        cnt[k] = (cnt[k] + ways[t]) % mod;
                }
            }
        }
        for (int k = 0; k < 2; ++k)
        {
            rk[k] = best[k] == 20 ? -1 : (best[k] > best[1 - k]);
            ways[k] = cnt[k];
        }
    }
    if (rk[0] < 0)
        return {"", 0};
    string ans;
    int k = 0;
    for (int i = 0; i < n; ++i)
    {
        Step t = path[i][k];
        ans += '0' + t.digit;
        k = t.prev;
    }
    return {ans, ways[0]};
}
int main()
{
    int n;
    string a, b, c;
    cin >> n >> a >> b >> c;
    auto x = solve(a, b, c), y = solve(b, a, c);
    if (x.first.empty() || (!y.first.empty() && y.first < x.first))
        swap(x, y);
    if (x.first.empty())
    {
        cout << -1 << "\n";
        return 0;
    }
    auto p = x.first.find_first_not_of('0');
    if (p == string::npos)
        cout << 0 << " " << x.second << "\n";
    else
    {
        if (x.first == y.first)
            x.second = (x.second + y.second) % mod;
        cout << x.first.substr(p) << " " << x.second << "\n";
    }
}

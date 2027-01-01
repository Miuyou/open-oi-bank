#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int mod = 998244353;

ll power(ll x, int k)
{
    ll y = 1;
    while (k)
    {
        if (k & 1)
            y = y * x % mod;
        x = x * x % mod;
        k >>= 1;
    }
    return y;
}

struct Group
{
    int cnt[4]{};
};
map<int, Group> first;
map<pair<int, int>, Group> second;
map<int, Group> record;

template <class T>
ll info(const map<T, Group> &g, int noise)
{
    ll x = 1, y = power(2, noise);
    for (auto &[key, row] : g)
    {
        int m = 0;
        for (int c : row.cnt)
            if (c)
            {
                m += c;
                y = y * power(c, c) % mod;
            }
        x = x * power(m, m) % mod;
    }
    return x * power(y, mod - 2) % mod;
}

int bit(int x, int k)
{
    return x >> k & 1;
}

int main()
{
    int n, ca = 0, cb = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x, y;
        cin >> x >> y;
        for (int a = 0; a < 2; ++a)
        {
            int u = bit(x, a);
            for (int b = 0; b < 2; ++b)
            {
                int v = bit(y, 2 * u + b);
                ++first[y].cnt[u];
                ++second[{x, u}].cnt[v];
                ++record[0].cnt[2 * u + v];
                ca += bit(x, 0) != bit(x, 1);
                cb += bit(y, 2 * u) != bit(y, 2 * u + 1);
            }
        }
    }
    cout << info(first, ca) << " " << info(second, cb) << " " << info(record, ca + cb) << "\n";
    return 0;
}

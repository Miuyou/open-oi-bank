#include <bits/stdc++.h>
using namespace std;
int n, k, m;
long long a[42], t, ans;
vector<long long> v[22][2];

void build(int x, int i, int b, long long s)
{
    if (x > m)
    {
        v[i][b].push_back(s);
        return;
    }
    build(x + 1, i, 0, s);
    build(x + 1, i + 1 - b, 1, s + a[x]);
}

void work(int x, int j, int c, long long s)
{
    if (x == m)
    {
        for (int b = 0; b < 2; ++b)
        {
            int i = k - j + b * c;
            if (i < 0 || i > m)
                continue;
            auto &u = v[i][b];
            auto p = equal_range(u.begin(), u.end(), t - s);
            ans += p.second - p.first;
        }
        return;
    }
    work(x - 1, j, 0, s);
    work(x - 1, j + 1 - c, 1, s + a[x]);
}

int main()
{
    cin >> n >> k >> t;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    m = n / 2;
    build(1, 0, 0, 0);
    for (int i = 0; i <= m; ++i)
    {
        for (int b = 0; b < 2; ++b)
            sort(v[i][b].begin(), v[i][b].end());
    }
    work(n, 0, 0, 0);
    cout << ans;
}

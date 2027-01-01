#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
struct item
{
    int u, c;
};
vector<item> a[N];
int id[N], c[N];
vector<int> d[225];
long long v[N], s[N], t[N];
int main()
{
    int n, g, q, m = 0, h = 0;
    cin >> n >> g >> q;
    for (int i = 1; i <= g; ++i)
    {
        int k;
        cin >> k;
        a[i].resize(k);
        for (auto &z : a[i])
            cin >> z.u >> z.c;
        m += k;
    }
    int b = sqrt(m);
    for (int i = 1; i <= g; ++i)
    {
        if ((int)a[i].size() <= b)
            continue;
        id[i] = ++h;
        d[h].resize(g + 1);
        for (auto z : a[i])
            c[z.u] = z.c;
        for (int j = 1; j <= g; ++j)
            for (auto z : a[j])
                d[h][j] += z.c * c[z.u];
        for (auto z : a[i])
            c[z.u] = 0;
    }
    while (q--)
    {
        int op, i, x;
        cin >> op >> i;
        if (op == 1)
        {
            cin >> x;
            if (id[i])
                t[id[i]] += x;
            else
            {
                for (auto z : a[i])
                    v[z.u] += x * z.c;
                for (int j = 1; j <= h; ++j)
                    s[j] += 1LL * x * d[j][i];
            }
        }
        else
        {
            long long ans = 0;
            if (id[i])
                ans = s[id[i]];
            else
                for (auto z : a[i])
                    ans += z.c * v[z.u];
            for (int j = 1; j <= h; ++j)
                ans += t[j] * d[j][i];
            cout << ans << "\n";
        }
    }
}

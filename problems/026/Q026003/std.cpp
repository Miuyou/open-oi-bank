#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int P = 1000000007;
int a[N], ver[N];
struct Capture
{
    int id, v, t;
};
struct Callback
{
    Capture b[2];
    bool ok[4];
} f[N];

int main()
{
    int n, q, cnt = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    while (q--)
    {
        int op, x, y;
        cin >> op >> x >> y;
        if (op <= 2)
        {
            if (op == 2)
                ++ver[x];
            a[x] = y;
        }
        else if (op == 3)
        {
            auto &g = f[++cnt];
            g.b[0] = {x, a[x], ver[x]};
            g.b[1] = {y, a[y], ver[y]};
            for (int j = 0; j < 4; ++j)
                g.ok[j] = 1;
        }
        else
        {
            auto &g = f[x];
            for (int j = 0; j < 4; ++j)
            {
                if (!g.ok[j])
                    continue;
                int sum = 0;
                for (int k = 0; k < 2; ++k)
                {
                    auto b = g.b[k];
                    if (j >> k & 1)
                    {
                        if (b.t != ver[b.id])
                        {
                            g.ok[j] = 0;
                            break;
                        }
                        sum += a[b.id];
                    }
                    else
                        sum += b.v;
                }
                if (sum != y)
                    g.ok[j] = 0;
            }
        }
    }
    long long ans = 1;
    for (int i = 1; i <= cnt; ++i)
    {
        int tot = 0;
        for (bool x : f[i].ok)
            tot += x;
        ans = ans * tot % P;
    }
    cout << ans << "\n";
}

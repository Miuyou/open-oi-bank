#include <bits/stdc++.h>
using namespace std;
const int N = 500010, mod = 998244353;
struct node
{
    long long a, b;
} v[N], f[N], g[N];
node join(node x, node y)
{
    return {x.a * y.a % mod, (x.b * y.a + y.b) % mod};
}
int main()
{
    int q, l = 0, r = 0;
    cin >> q;
    f[0] = g[0] = {1, 0};
    while (q--)
    {
        int t;
        cin >> t;
        if (t == 1)
        {
            ++r;
            cin >> v[r].a >> v[r].b;
            f[r] = join(f[r - 1], v[r]);
        }
        else if (t == 2)
        {
            if (!l)
                while (r)
                {
                    g[l + 1] = join(v[r--], g[l]);
                    ++l;
                }
            --l;
        }
        else
        {
            int x;
            cin >> x;
            node u = join(g[l], f[r]);
            cout << (u.a * x + u.b) % mod << '\n';
        }
    }
}

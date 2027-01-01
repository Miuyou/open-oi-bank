#include <bits/stdc++.h>
using namespace std;
const int B = 31, N = 200010, mod = 1000000007;
struct Query
{
    int l, x, id;
};
vector<Query> ask[N];
int a[N], p[N], ans[N], v[B], pos[B];
void insert(int x, int i)
{
    for (int j = B - 1; j >= 0; --j)
    {
        if (!(x >> j & 1))
            continue;
        if (!v[j])
        {
            v[j] = x;
            pos[j] = i;
            return;
        }
        if (i > pos[j])
        {
            swap(i, pos[j]);
            swap(x, v[j]);
        }
        x ^= v[j];
    }
}
int main()
{
    int n, q;
    cin >> n >> q;
    p[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        p[i] = p[i - 1] * 2 % mod;
    }
    for (int i = 1; i <= q; ++i)
    {
        int l, r, x, b;
        cin >> l >> r >> x >> b;
        ask[r].push_back({l, x + (b << 30), i});
    }
    for (int r = 1; r <= n; ++r)
    {
        insert(a[r] + (1 << 30), r);
        for (auto [l, x, id] : ask[r])
        {
            int d = 0;
            for (int j = B - 1; j >= 0; --j)
            {
                if (pos[j] < l)
                    continue;
                ++d;
                if (x >> j & 1)
                    x ^= v[j];
            }
            if (!x)
                ans[id] = p[r - l + 1 - d];
        }
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
}

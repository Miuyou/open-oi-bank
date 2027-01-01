#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
using bits = bitset<256>;
struct plan
{
    int w, a[10];
    bool operator<(const plan &y) const
    {
        return w < y.w;
    }
} p[N];
bits base[256], v[256];
int k, m, tot, w[256];

bits get(int a[])
{
    int mask[10] = {};
    for (int i = 2; i <= k; ++i)
        mask[a[i]] |= 1 << (i - 2);
    bits s;
    s[0] = 1;
    for (int i = 1; i <= k; ++i)
        if (i != a[1] && mask[i])
            s |= s << mask[i];
    return s;
}

bool insert(bits x)
{
    for (int i = m - 1; i >= 0; --i)
    {
        if (!x[i])
            continue;
        if (!base[i][i])
        {
            base[i] = x;
            return true;
        }
        x ^= base[i];
    }
    return false;
}

int main()
{
    int n, q;
    cin >> k >> n >> q;
    m = 1 << (k - 1);
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i].w;
        for (int j = 1; j <= k; ++j)
            cin >> p[i].a[j];
    }
    sort(p + 1, p + n + 1);
    for (int i = 1; i <= n; ++i)
    {
        bits x = get(p[i].a);
        if (insert(x))
        {
            v[tot] = x;
            w[tot++] = p[i].w;
        }
    }
    while (q--)
    {
        int a[10], ans = -1;
        for (int i = 1; i <= k; ++i)
            cin >> a[i];
        bits x = get(a);
        for (int i = 0; i < tot; ++i)
        {
            if ((x & v[i]).count() & 1)
            {
                ans = w[i];
                break;
            }
        }
        cout << ans << "\n";
    }
}

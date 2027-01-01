#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, q, b, a[N], L[N], R[N], bak[N];
long long p[N], ans[N];
struct node
{
    int l, r, id;
    bool operator<(const node &x) const
    {
        if ((l - 1) / b != (x.l - 1) / b)
            return (l - 1) / b < (x.l - 1) / b;
        return r < x.r;
    }
} v[N];
int main()
{
    cin >> n >> q;
    b = sqrt(n);
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= q; ++i)
    {
        cin >> v[i].l >> v[i].r;
        v[i].id = i;
    }
    sort(v + 1, v + q + 1);
    int len = 0, r = 0;
    long long mx = 0;
    for (int i = 1; i <= q; ++i)
    {
        int l = v[i].l, y = v[i].r, id = v[i].id;
        if (l > len)
        {
            len = min(n, ((l - 1) / b + 1) * b);
            r = len;
            mx = 0;
            fill(L + 1, L + n + 1, 0);
            fill(R + 1, R + n + 1, 0);
        }
        while (r < y)
        {
            int c = a[++r];
            if (!L[c])
                L[c] = r;
            R[c] = r;
            mx = max(mx, p[r] - p[L[c]]);
        }
        ans[id] = mx;
        for (int j = min(len, y); j >= l; --j)
        {
            int c = a[j];
            bak[j] = R[c];
            if (!R[c])
                R[c] = j;
            ans[id] = max(ans[id], p[R[c]] - p[j]);
        }
        for (int j = l; j <= min(len, y); ++j)
            R[a[j]] = bak[j];
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << '\n';
}

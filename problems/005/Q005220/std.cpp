#include <bits/stdc++.h>
using namespace std;
const int N = 50010, M = 240;
int n, q, b, L[M], R[M], id[N];
long long a[N], tag[M], v[N], s[N];
void build(int x)
{
    int l = L[x], r = R[x];
    for (int i = l; i <= r; ++i)
        v[i] = a[i];
    sort(v + l, v + r + 1);
    for (int i = r; i >= l; --i)
        s[i] = v[i] + (i == r ? 0 : s[i + 1]);
}
int main()
{
    cin >> n >> q;
    b = sqrt(n);
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        id[i] = (i - 1) / b + 1;
        if (!L[id[i]])
            L[id[i]] = i;
        R[id[i]] = i;
    }
    for (int i = 1; i <= id[n]; ++i)
        build(i);
    while (q--)
    {
        int t, l, r, d;
        cin >> t >> l >> r >> d;
        long long ans = 0;
        for (int x = id[l]; x <= id[r]; ++x)
        {
            if (l <= L[x] && R[x] <= r)
            {
                if (t == 1)
                    tag[x] += d;
                else
                {
                    long long h = d - tag[x];
                    int i = upper_bound(v + L[x], v + R[x] + 1, h) - v;
                    if (i <= R[x])
                        ans += s[i] - h * (R[x] - i + 1);
                }
            }
            else
            {
                for (int i = max(L[x], l); i <= min(R[x], r); ++i)
                {
                    if (t == 1)
                        a[i] += d;
                    else
                        ans += max(0LL, a[i] + tag[x] - d);
                }
                if (t == 1)
                    build(x);
            }
        }
        if (t == 2)
            cout << ans << '\n';
    }
}

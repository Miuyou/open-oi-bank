#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
long long s[N], mn[N * 4];

void build(int p, int l, int r)
{
    if (l == r)
    {
        mn[p] = s[l];
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    mn[p] = min(mn[p * 2], mn[p * 2 + 1]);
}

long long query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return mn[p];
    int mid = (l + r) / 2;
    long long ans = 1LL << 60;
    if (x <= mid)
        ans = min(ans, query(p * 2, l, mid, x, y));
    if (y > mid)
        ans = min(ans, query(p * 2 + 1, mid + 1, r, x, y));
    return ans;
}

int findpos(int p, int l, int r, int x, int y, long long t)
{
    if (r < x || l > y || mn[p] >= t)
        return 0;
    if (l == r)
        return l;
    int mid = (l + r) / 2;
    int i = findpos(p * 2, l, mid, x, y, t);
    if (i)
        return i;
    return findpos(p * 2 + 1, mid + 1, r, x, y, t);
}

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        s[i + n] = s[i];
    }
    for (int i = 1; i <= 2 * n; ++i)
        s[i] += s[i - 1];
    build(1, 1, 2 * n);
    while (q--)
    {
        int l;
        long long x;
        cin >> l >> x;
        int r = l + n - 1;
        long long h = x + query(1, 1, 2 * n, l, r) - s[l - 1], k = 0;
        if (h >= 0)
        {
            if (s[n] >= 0)
            {
                cout << -1 << '\n';
                continue;
            }
            k = h / (-s[n]) + 1;
        }
        int i = findpos(1, 1, 2 * n, l, r, s[l - 1] - x - k * s[n]);
        cout << k * n + i - l + 1 << '\n';
    }
}

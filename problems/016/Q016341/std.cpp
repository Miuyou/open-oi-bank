#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N], suf[N], t[4 * N];
void match(const string &s, const string &p, int f[])
{
    string v = p + "#" + s;
    int n = v.size(), m = p.size();
    vector<int> z(n);
    for (int i = 1, l = 0, r = 0; i < n; ++i)
    {
        if (i < r)
            z[i] = min(z[i - l], r - i);
        while (i + z[i] < n && v[z[i]] == v[i + z[i]])
            ++z[i];
        if (i + z[i] > r)
        {
            l = i;
            r = i + z[i];
        }
    }
    for (int i = m + 1; i < n; ++i)
        f[i - m] = z[i];
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        t[p] = b[l];
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    t[p] = max(t[p * 2], t[p * 2 + 1]);
}
int first(int p, int l, int r, int x, int d)
{
    if (r < x || t[p] < d)
        return 0;
    if (l == r)
        return l;
    int mid = (l + r) / 2;
    int u = first(p * 2, l, mid, x, d);
    if (u)
        return u;
    return first(p * 2 + 1, mid + 1, r, x, d);
}
int main()
{
    string s, p, q;
    cin >> s >> p >> q;
    int n = s.size();
    match(s, p, a);
    match(s, q, b);
    build(1, 1, n);
    for (int i = n; i; --i)
        suf[i] = max(suf[i + 1], b[i]);
    for (int i = 1; i <= n; ++i)
    {
        int l = 0, r = a[i];
        while (l < r)
        {
            int mid = (l + r + 1) / 2;
            if (suf[i + mid] >= mid)
                l = mid;
            else
                r = mid - 1;
        }
        cout << l << " " << (l ? first(1, 1, n, i + l, l) : 0) << "\n";
    }
}

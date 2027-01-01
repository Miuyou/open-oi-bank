#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int f[N], c[N];
long long l[N], r[N], w[N], s[N], ans;
int find(int x)
{
    if (x == f[x])
        return x;
    int p = f[x];
    f[x] = find(p);
    w[x] += w[p];
    return f[x];
}
long long cost(int x)
{
    return l[x] * c[x] + s[x];
}
bool link(int x, int y, long long t)
{
    int a = find(x), b = find(y);
    t += w[x] - w[y];
    if (a == b)
        return t == 0;
    if (c[a] < c[b])
    {
        swap(a, b);
        t = -t;
    }
    ans -= cost(a) + cost(b);
    l[a] = max(l[a], l[b] - t);
    r[a] = min(r[a], r[b] - t);
    if (l[a] > r[a])
        return false;
    w[b] = t;
    f[b] = a;
    s[a] += s[b] + c[b] * t;
    c[a] += c[b];
    ans += cost(a);
    return true;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> l[i] >> r[i];
        f[i] = i;
        c[i] = 1;
        ans += l[i];
    }
    bool ok = true;
    while (q--)
    {
        int x, y;
        long long d;
        cin >> x >> y >> d;
        if (ok)
            ok = link(x, y, d);
        cout << (ok ? ans : -1) << "\n";
    }
}

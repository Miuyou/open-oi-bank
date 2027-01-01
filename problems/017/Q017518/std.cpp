#include <bits/stdc++.h>
using namespace std;
const int V = 200000;
const long long inf = 1LL << 60;
long long l[V + 1], r[V + 1], best;
void add(int x, long long v)
{
    best = min(best, v);
    for (int i = x; i <= V; i += i & -i)
        l[i] = min(l[i], v - x);
    for (int i = V + 1 - x; i <= V; i += i & -i)
        r[i] = min(r[i], v + x);
}
long long get(int x)
{
    long long v = inf;
    for (int i = x; i; i -= i & -i)
        v = min(v, l[i] + x);
    for (int i = V + 1 - x; i; i -= i & -i)
        v = min(v, r[i] - x);
    return v;
}
int main()
{
    int n, p, b;
    cin >> n >> p >> b;
    fill(l, l + V + 1, inf);
    fill(r, r + V + 1, inf);
    add(b, 0);
    long long s = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x, d;
        cin >> x >> d;
        int w = abs(p - x);
        long long v = get(x) + d - w;
        s += w;
        add(p, v);
        p = x;
    }
    cout << best + s;
}

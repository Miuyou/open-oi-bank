#include <bits/stdc++.h>
using namespace std;
long long l[4], r[4] = {0, 1000000, 1000000, 2000000};
bool bound[4];
long long p, q;
long long value(long long s)
{
    long long x = min(r[1], s - l[2]);
    return p * x + q * (s - x);
}
int main()
{
    int n;
    cin >> n >> p >> q;
    for (int i = 1; i <= n; ++i)
    {
        int t;
        long long a, b;
        cin >> t >> a >> b;
        l[t] = max(l[t], a);
        if (b != -1)
        {
            r[t] = min(r[t], b);
            bound[t] = 1;
        }
    }
    long long a = max(l[3], l[1] + l[2]), b = min(r[3], r[1] + r[2]);
    if (l[1] > r[1] || l[2] > r[2] || a > b)
    {
        cout << "EMPTY\n";
        return 0;
    }
    if (!bound[3] && ((p > 0 && !bound[1]) || (q > 0 && !bound[2])))
    {
        cout << "INF\n";
        return 0;
    }
    if (p < q)
    {
        swap(p, q);
        swap(l[1], l[2]);
        swap(r[1], r[2]);
    }
    long long k = min(b, max(a, r[1] + l[2]));
    cout << max({value(a), value(b), value(k)}) << "\n";
}

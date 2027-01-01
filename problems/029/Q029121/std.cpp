#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
const long long D = 43046721;
int n;
long long a[N], b[N], c[N];

long long value(int i, long long p)
{
    return (a[i] * p + b[i] * D) * p + c[i] * D * D;
}

long long spread(long long p)
{
    long long lo = value(1, p), hi = lo;
    for (int i = 2; i <= n; ++i)
    {
        long long v = value(i, p);
        lo = min(lo, v);
        hi = max(hi, v);
    }
    return hi - lo;
}

int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i] >> c[i];
    long long l = 0, r = D;
    for (int step = 0; step < 16; ++step)
    {
        long long d = (r - l) / 3;
        long long x = l + d, y = r - d;
        long long u = spread(x), v = spread(y);
        if (u < v)
            r = y;
        else if (u > v)
            l = x;
        else
        {
            l = x;
            r = y;
        }
    }
    cout << (100 * (l + r) + D) / (2 * D) << '\n';
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long b, l, r;
    cin >> n >> b >> l;
    r = l;
    for (int i = 2; i <= n; ++i)
    {
        long long x;
        cin >> x;
        l = min(l, x);
        r = max(r, x);
    }
    long long p = (l + r) / (2 * b);
    if ((l + r) % (2 * b) < 0)
        --p;
    long long d = max(b * p - l, r - b * p);
    long long e = max(b * (p + 1) - l, r - b * (p + 1));
    if (e < d)
        cout << e << " " << p + 1;
    else
        cout << d << " " << p;
}

#include <bits/stdc++.h>
using namespace std;
int width(long long l, long long r)
{
    long long t = 1;
    for (int b = 1;; ++b)
    {
        if (-t <= l && r < t)
            return b;
        t *= 2;
    }
}
int main()
{
    int n;
    long long s = 0, l = 0, r = 0, u = 0, v = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        s += x;
        l = min(l, s);
        r = max(r, s);
        if (x < 0)
            u += x;
        else
            v += x;
    }
    cout << width(l, r) << " " << width(u, v);
}

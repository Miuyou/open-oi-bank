#include <bits/stdc++.h>
using namespace std;
long long w, h, g;
long long fit(long long len, long long size)
{
    return (len + g) / (size + g);
}
long long plan(long long u, long long v)
{
    return fit(w, u) * fit(h, v);
}
int main()
{
    long long a, b;
    cin >> w >> h >> a >> b >> g;
    long long x = plan(a, b), y = plan(b, a);
    if (x >= y)
        cout << "A " << x;
    else
        cout << "B " << y;
}

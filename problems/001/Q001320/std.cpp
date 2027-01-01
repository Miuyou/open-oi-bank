#include <bits/stdc++.h>
using namespace std;
long long place(long long p, long long len, int a)
{
    return (p + a - 1) / a * a + len;
}
long long sizeOf(long long h, long long s, int a, bool first)
{
    long long p = 0;
    if (first)
        p = place(p, h, 1);
    p = place(p, s, a);
    if (!first)
        p = place(p, h, 1);
    p = place(p, 2, 2);
    return place(p, 0, max(2, a));
}
int main()
{
    long long m, h, s;
    int a;
    cin >> m >> h >> s >> a;
    long long x = sizeOf(h, s, a, true), y = sizeOf(h, s, a, false);
    if (x <= y)
        cout << "A " << x * m;
    else
        cout << "B " << y * m;
}

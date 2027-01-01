#include <bits/stdc++.h>
using namespace std;
int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        long long u, v, s, t, p, q;
        cin >> u >> v >> s >> t >> p >> q;
        long long x = p - u * q, y = p - v * q;
        if (abs(x) * t != abs(y) * s)
            puts("NONE");
        else if ((x < 0) != (y < 0))
            puts("IN");
        else
            puts(abs(x) < abs(y) ? "B" : "C");
    }
}

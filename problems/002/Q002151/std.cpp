#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    cin >> s;
    long long u = 0, r = 1;
    for (char c : s)
    {
        u = u * 10 + (c - '0');
        r *= 10;
    }
    long long v = 0, t = 1, p = 0, q = r;
    int n = s.size(), at = 0;
    for (int i = 0; i < n; ++i)
    {
        long long x = u - v, y = r - t, g = gcd(x, y);
        if (y / g < q)
        {
            p = x / g;
            q = y / g;
            at = i + 1;
        }
        v = v * 10 + (s[i] - '0');
        t *= 10;
    }
    cout << p << " " << q << " " << at << "\n";
}

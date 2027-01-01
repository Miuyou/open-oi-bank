#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long s, p;
    cin >> s >> p;
    long long d = s * s - 4 * p, l = 0, r = s;
    while (l < r)
    {
        long long m = (l + r + 1) / 2;
        if (m * m <= d)
            l = m;
        else
            r = m - 1;
    }
    if (l * l != d || (s - l) % 2 || l == s)
        cout << -1;
    else
        cout << (s - l) / 2 << " " << (s + l) / 2;
}

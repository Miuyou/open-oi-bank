#include <bits/stdc++.h>
using namespace std;
int readMod(const string &s, int m)
{
    long long r = 0;
    for (char c : s)
        if (c != '-')
            r = (10 * r + c - '0') % m;
    if (s[0] == '-')
        r = (m - r) % m;
    return r;
}
int main()
{
    int m;
    string a, b;
    cin >> m >> a >> b;
    int x = readMod(a, m), y = readMod(b, m);
    cout << (x + y) % m << ' ' << (x - y + m) % m << ' ' << 1LL * x * y % m;
}

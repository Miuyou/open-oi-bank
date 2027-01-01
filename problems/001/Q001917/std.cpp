#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, m, p;
    string s;
    cin >> n >> m >> p >> s;
    long long x = 0, b = 1, ans = 0;
    for (char c : s)
    {
        x = (x * 10 + c - '0') % p;
        b = b * 10 % p;
    }
    long long g = gcd(n, m);
    while (g)
    {
        if (g & 1)
            ans = (ans * b + x) % p;
        x = (x * b + x) % p;
        b = b * b % p;
        g >>= 1;
    }
    cout << ans;
}

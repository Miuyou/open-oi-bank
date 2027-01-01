#include <bits/stdc++.h>
using namespace std;
const long long mod = 1000000007, inv = (mod + 1) / 2;
int main()
{
    string s;
    cin >> s;
    long long a = 0, b = 0;
    for (char c : s)
    {
        int d = c - '0';
        b = (101 * b + 20 * d * a + d * d) % mod * inv % mod;
        a = (11 * a + d) % mod * inv % mod;
    }
    cout << (b - a * a % mod + mod) % mod;
}

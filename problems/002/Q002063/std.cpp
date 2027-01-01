#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, a, m;
    string s;
    cin >> n >> a >> m >> s;
    long long p[10];
    p[0] = 1 % m;
    for (int i = 1; i < 10; ++i)
        p[i] = p[i - 1] * a % m;
    long long x = p[0], ans = 0;
    for (char c : s)
    {
        long long x2 = x * x % m, x4 = x2 * x2 % m, x8 = x4 * x4 % m;
        x = x8 * x2 % m * p[c - '0'] % m;
        ans = (ans + x) % m;
    }
    cout << ans;
}

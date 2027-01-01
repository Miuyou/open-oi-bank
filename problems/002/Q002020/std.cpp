#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long l, r, m, p;
        scanf("%lld%lld%lld%lld", &l, &r, &m, &p);
        long long len = r - l + 1, c = len / m, k = len % m;
        long long x = (l % m + m) % m;
        long long full = m * (m - 1) / 2;
        long long tail = k * x + k * (k - 1) / 2 - m * max(0LL, x + k - m);
        cout << (c % p * (full % p) + tail) % p << '\n';
    }
}

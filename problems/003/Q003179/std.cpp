#include <bits/stdc++.h>
using namespace std;
long long b, m;
pair<long long, long long> calc(long long n)
{
    if (n == 0)
        return {1 % m, 0};
    auto [p, s] = calc(n / 2);
    s = s * (1 + p) % m;
    p = p * p % m;
    if (n & 1)
    {
        s = (s + p) % m;
        p = p * b % m;
    }
    return {p, s};
}
int main()
{
    long long a, l, r;
    cin >> a >> b >> l >> r >> m;
    cout << (calc(r + 1).second - calc(l).second + m) * a % m;
}

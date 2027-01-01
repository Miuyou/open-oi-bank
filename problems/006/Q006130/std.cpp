#include <bits/stdc++.h>
using namespace std;
const int p = 998244353;
struct node
{
    long long s, x, y;
};
node get(long long n, long long a, long long b, long long c)
{
    if (!n)
        return {0, 0, 0};
    long long h = n * (n - 1) / 2 % p;
    if (a >= c || b >= c)
    {
        long long u = a / c, v = b / c;
        node t = get(n, a % c, b % c, c);
        long long k = n * (n - 1) % p * (2 * n - 1) % p * 166374059 % p;
        long long s = (t.s + u * h + v * n) % p, x = (t.x + u * k + v * h) % p;
        long long y = (t.y + u * u % p * k + 2 * u * v % p * h + v * v % p * n) % p;
        y = (y + 2 * u * t.x + 2 * v * t.s) % p;
        return {s, x, y};
    }
    if (!a)
        return {0, 0, 0};
    long long m = (a * (n - 1) + b) / c;
    node t = get(m, c, c - b + a - 1, a);
    long long s = (n * m - t.s + p) % p;
    long long x = (h * m % p - (t.y - t.s) * (p + 1) / 2 % p + p) % p;
    long long y = (n * m % p * m % p - 2 * t.x - t.s + 3LL * p) % p;
    return {s, x, y};
}
int main()
{
    long long n, a, b, c;
    cin >> n >> a >> b >> c;
    node v = get(n, a, b, c);
    cout << v.s << " " << (v.x + (v.s + v.y) * (p + 1) / 2) % p;
}

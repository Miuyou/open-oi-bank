#include <bits/stdc++.h>
using namespace std;
long long power(long long a, long long b, long long m)
{
    long long ans = 1 % m;
    for (a %= m; b; b >>= 1)
    {
        if (b & 1)
            ans = ans * a % m;
        a = a * a % m;
    }
    return ans;
}
long long p, w;
struct node
{
    long long x, y;
};
node mul(node a, node b)
{
    return {(a.x * b.x + a.y * b.y % p * w) % p, (a.x * b.y + a.y * b.x) % p};
}
long long root(long long d)
{
    mt19937 gen(chrono::steady_clock::now().time_since_epoch().count());
    uniform_int_distribution<int> pick(0, p - 1);
    long long a;
    do
    {
        a = pick(gen);
        w = (a * a - d + p) % p;
    } while (power(w, (p - 1) / 2, p) != p - 1);
    node x = {a, 1}, ans = {1, 0};
    for (int i = (p + 1) / 2; i; i >>= 1)
    {
        if (i & 1)
            ans = mul(ans, x);
        x = mul(x, x);
    }
    return ans.x;
}
int main()
{
    long long a, b, c;
    cin >> p >> a >> b >> c;
    if (p == 2)
    {
        int x = !c, y = (a + b + c) % 2 == 0;
        cout << x + y << " " << (x ? 0 : y ? 1
                                           : -1);
    }
    else if (!a)
    {
        if (b)
            cout << 1 << " " << (p - c) * power(b, p - 2, p) % p;
        else if (!c)
            cout << p << " 0";
        else
            cout << "0 -1";
    }
    else
    {
        long long d = (b * b % p - 4 * a * c % p + p) % p;
        if (d && power(d, (p - 1) / 2, p) != 1)
        {
            cout << "0 -1";
            return 0;
        }
        long long t = power(2 * a, p - 2, p), x = d ? root(d) : 0;
        cout << (d ? 2 : 1) << " " << min((p - b + x) * t % p, (2 * p - b - x) * t % p);
    }
}

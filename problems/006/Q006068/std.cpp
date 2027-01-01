#include <bits/stdc++.h>
using namespace std;
long long exgcd(long long a, long long b, long long &x, long long &y)
{
    if (!b)
    {
        x = 1;
        y = 0;
        return a;
    }
    long long d = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return d;
}
long long m[1510], a[1510], s[1510], w[1510];
int main()
{
    int n;
    cin >> n >> m[n + 1];
    for (int i = 1; i <= n; ++i)
        cin >> m[i] >> a[i];
    fill(w + 1, w + n + 2, 1);
    for (int i = 1; i <= n; ++i)
    {
        long long x, y;
        exgcd(w[i], m[i], x, y);
        long long d = ((a[i] - s[i]) * x % m[i] + m[i]) % m[i];
        for (int j = i + 1; j <= n + 1; ++j)
        {
            s[j] = (s[j] + w[j] * d) % m[j];
            w[j] = w[j] * m[i] % m[j];
        }
    }
    cout << s[n + 1];
}

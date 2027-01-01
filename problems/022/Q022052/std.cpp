#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long a[N];
void answer(long long p, long long q)
{
    long long d = gcd(p, q);
    cout << p / d << " " << q / d;
}
long long sum[N], sq[N];
void add(int x, long long b)
{
    sum[x] += b;
    sq[x] += b * b;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long s = 0;
    while (m--)
    {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        long long p = a[u] * a[v];
        s += w * w * p * (100 - p);
        add(u, w * a[v]);
        add(v, w * a[u]);
    }
    for (int i = 1; i <= n; ++i)
        s += a[i] * (10 - a[i]) * (sum[i] * sum[i] - sq[i]);
    answer(s, 10000);
}

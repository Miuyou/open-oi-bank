#include <bits/stdc++.h>
using namespace std;
long long a[200005];

long long serve(long long &x, long long &y, int u, int v)
{
    x += u;
    long long k = min(y, 1LL * v);
    y -= k;
    return k;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long sum = 0;
    while (q--)
    {
        int i, j, u, v;
        cin >> i >> j >> u >> v;
        sum += serve(a[i], a[j], u, v);
    }
    cout << sum << '\n';
    for (int i = 1; i <= n; ++i)
        cout << a[i] << ' ';
}

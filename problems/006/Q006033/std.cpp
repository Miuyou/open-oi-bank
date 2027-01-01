#include <bits/stdc++.h>
using namespace std;
long long m;
int a[200010];
struct node
{
    long long x, y, z;
};
node join(node u, node v)
{
    return {u.x * v.x % m, (u.y * v.x + u.z * v.y) % m, u.z * v.z % m};
}
int main()
{
    int n;
    long long k, sum = 0;
    cin >> n >> k >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        sum = (sum + a[i]) % m;
    }
    node f = {m - 1, 1, (n - 1) % m}, g = {1, 0, 1};
    for (; k; k >>= 1)
    {
        if (k & 1)
            g = join(g, f);
        f = join(f, f);
    }
    for (int i = 1; i <= n; ++i)
        cout << (a[i] * g.x + sum * g.y) % m << (i == n ? '\n' : ' ');
}

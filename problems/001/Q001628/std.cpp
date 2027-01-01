#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
struct card
{
    long long a, b;
} p[200010];
bool cmp(card x, card y)
{
    return x.b * (y.a - 1) > y.b * (x.a - 1);
}
int main()
{
    int n, m = 0;
    long long x;
    cin >> n >> x;
    for (int i = 1; i <= n; ++i)
    {
        long long a, b;
        scanf("%lld%lld", &a, &b);
        if (a != 1 || b)
            p[++m] = {a, b};
    }
    sort(p + 1, p + m + 1, cmp);
    for (int i = 1; i <= m; ++i)
        x = (p[i].a * x + p[i].b) % mod;
    cout << x;
}

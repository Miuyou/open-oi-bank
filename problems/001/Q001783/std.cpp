#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int x[N], y[N];
map<int, int> a, b;
map<pair<int, int>, int> c;
long long ans;
void add(int u, int v, int d)
{
    a[u] += d;
    b[v] += d;
    c[{u, v}] += d;
    ans += d * (a[u] + b[v] - 2 * c[{u, v}]);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d", &x[i], &y[i]);
        add(x[i], y[i], 1);
    }
    while (q--)
    {
        int i;
        scanf("%d", &i);
        add(x[i], y[i], -1);
        scanf("%d%d", &x[i], &y[i]);
        add(x[i], y[i], 1);
        printf("%lld\n", ans);
    }
}

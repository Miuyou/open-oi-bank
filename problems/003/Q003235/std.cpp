#include <bits/stdc++.h>
using namespace std;
int p[300005];
int main()
{
    int n;
    long long ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &p[i]);
        ans += p[i] * 100;
    }
    for (int i = 1; i < n; ++i)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        ans -= p[u] * p[v];
    }
    cout << ans;
}

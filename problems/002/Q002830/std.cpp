#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
struct edge
{
    int w, t;
    bool operator<(const edge &b) const
    {
        return w < b.w;
    }
};
edge e[N];
int main()
{
    int n, m, k = 0;
    cin >> n >> m;
    for (int i = 1; i < n; ++i)
    {
        int w;
        scanf("%d", &w);
        e[++k] = {w, 0};
    }
    for (int i = 1; i < m; ++i)
    {
        int w;
        scanf("%d", &w);
        e[++k] = {w, 1};
    }
    sort(e + 1, e + k + 1);
    long long ans = 0;
    for (int i = 1; i <= k; ++i)
    {
        if (!e[i].t)
        {
            ans += 1LL * e[i].w * m;
            n--;
        }
        else
        {
            ans += 1LL * e[i].w * n;
            m--;
        }
    }
    cout << ans;
}

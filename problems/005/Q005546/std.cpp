#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, p[N], d[N], q[N], r;
void build()
{
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        ++d[p[i]];
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            q[++r] = i;
    for (int i = 1; i <= r; ++i)
    {
        int x = p[q[i]];
        if (!--d[x])
            q[++r] = x;
    }
}

int w[N];
int main()
{
    cin >> n;
    build();
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        if (d[i])
        {
            int best = INT_MAX;
            for (int x = i; d[x]; x = p[x])
            {
                d[x] = 0;
                best = min(best, w[x]);
            }
            ans += best;
        }
    cout << ans;
}

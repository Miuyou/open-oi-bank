#include <bits/stdc++.h>
using namespace std;
int a[200005], w[200005];
bool vis[200005];

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long g = 1000000000;
    for (int i = 1; i <= n; ++i)
    {
        cin >> w[i];
        g = min(g, 1LL * w[i]);
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        if (!vis[i])
        {
            long long s = 0, b = 1000000000;
            int k = 0;
            for (int j = i; !vis[j]; j = a[j])
            {
                vis[j] = true;
                s += w[j];
                b = min(b, 1LL * w[j]);
                ++k;
            }
            ans += min(s + (k - 2) * b, s + b + (k + 1) * g);
        }
    cout << ans;
}

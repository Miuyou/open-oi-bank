#include <bits/stdc++.h>
using namespace std;
int a[200005];
bool vis[200005];

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    int steps = 0;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        if (!vis[i])
        {
            int k = 0;
            for (int j = i; !vis[j]; j = a[j])
            {
                vis[j] = true;
                ++k;
            }
            steps += k - 1;
            ans += 1LL * k * (k - 1) / 2;
        }
    cout << steps << ' ' << ans;
}

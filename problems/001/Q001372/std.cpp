#include <bits/stdc++.h>
using namespace std;
int a[200005];
bool vis[200005];

int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    int ans = 0;
    for (int i = 0; i < n; ++i)
        if (!vis[i])
        {
            int k = 0;
            for (int j = i; !vis[j]; j = a[j])
            {
                vis[j] = true;
                ++k;
            }
            if (i == 0)
                ans += k - 1;
            else if (k > 1)
                ans += k + 1;
        }
    cout << ans;
}

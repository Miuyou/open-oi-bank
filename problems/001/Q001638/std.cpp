#include <bits/stdc++.h>
using namespace std;
int h[300010];
int main()
{
    int n, d, ans = 0;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &h[i]);
    sort(h + 1, h + n + 1);
    for (int i = 1; i <= n; ++i)
    {
        if (i < n && h[i + 1] - h[i] <= d)
            i++;
        ans++;
    }
    cout << ans;
}

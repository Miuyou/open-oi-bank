#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], b[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        p[a] = i;
    }
    for (int x = 1; x <= n; ++x)
    {
        for (int y = x * 2; y <= n; y += x)
        {
            int i = min(p[x], p[y]), j = max(p[x], p[y]);
            if (j - i <= k)
                b[j] = max(b[j], i);
        }
    }
    int h = 0;
    long long ans = 0;
    for (int r = 1; r <= n; ++r)
    {
        h = max(h, b[r]);
        ans += r - h;
    }
    cout << ans;
}

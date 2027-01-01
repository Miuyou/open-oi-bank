#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
int h[N], c[N], f[N];
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> h[i] >> c[i];
        f[i] = 1;
        for (int j = 1; j < i; ++j)
        {
            if (h[j] < h[i] && c[j] != c[i])
                f[i] = max(f[i], f[j] + 1);
        }
        ans = max(ans, f[i]);
    }
    cout << ans;
}

#include <bits/stdc++.h>
using namespace std;
int f[5010];
bool used[5010];
int main()
{
    int n, k, d, m;
    cin >> n >> k >> d >> m;
    for (int i = 1; i <= k; ++i)
    {
        int x;
        cin >> x;
        used[x - (i - 1) * d] = true;
    }
    n -= (k - 1) * d;
    int ans = 1 % m, r = 0;
    f[0] = 1 % m;
    for (int i = n; i >= 1; --i)
    {
        if (used[i])
            ++r;
        else if (r)
            ans = (ans + f[r - 1]) % m;
        for (int j = k; j > 0; --j)
            f[j] = (f[j] + f[j - 1]) % m;
    }
    cout << ans << "\n";
}

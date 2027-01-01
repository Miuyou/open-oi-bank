#include <bits/stdc++.h>
using namespace std;
bool vis[5000010];
long long f[5000010];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        f[i] = f[i - 1];
        if (!vis[i])
        {
            f[i] += i - 1;
            if (1LL * i * i <= n)
                for (int j = i * i; j <= n; j += i)
                    vis[j] = 1;
        }
        else if (i == 4)
            f[i] += 2;
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        cout << f[r] - f[l - 1] << '\n';
    }
}

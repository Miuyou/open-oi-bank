#include <bits/stdc++.h>
using namespace std;
int a[20];
bool f[1 << 20], vis[1 << 20];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    f[0] = vis[0] = 1;
    for (int s = 1; s < (1 << n); ++s)
    {
        int b = 0;
        for (int i = 0; i < n; ++i)
            if (s >> i & 1)
                b ^= a[i];
        if (b & (b >> 1))
            continue;
        for (int i = 0; i < n; ++i)
            if ((s >> i & 1) && f[s ^ (1 << i)])
            {
                f[s] = vis[b] = 1;
                break;
            }
    }
    cout << count(vis, vis + (1 << m), true);
}

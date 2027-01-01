#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
int a[N], f[N], vis[N];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        int d = 0;
        f[i] = c + i * i;
        for (int j = i; j >= 1; --j)
        {
            if (vis[a[j]] != i)
            {
                vis[a[j]] = i;
                d++;
            }
            f[i] = min(f[i], f[j - 1] + c + d * d);
        }
    }
    cout << f[n];
}

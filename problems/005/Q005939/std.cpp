#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
bool vis[N], f[N], bad[N];
int main()
{
    int n, l, r;
    cin >> n >> l >> r;
    int m = r;
    while (n--)
    {
        int x;
        cin >> x;
        vis[x] = 1;
        m = max(m, x);
    }
    for (int i = 2; i <= m; ++i)
        if (!f[i])
        {
            bool flag = vis[i];
            for (int j = i + i; j <= m; j += i)
            {
                f[j] = 1;
                if (vis[j])
                    flag = 1;
            }
            if (flag)
                for (int j = i; j <= r; j += i)
                    bad[j] = 1;
        }
    int cnt = 0;
    long long sum = 0;
    for (int i = l; i <= r; ++i)
        if (!bad[i])
        {
            ++cnt;
            sum += i;
        }
    cout << cnt << " " << sum;
}

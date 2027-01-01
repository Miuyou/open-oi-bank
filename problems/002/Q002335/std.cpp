#include <bits/stdc++.h>
using namespace std;
const int N = 2005;
int h[N], a[N], st[N];
long long f[N];
char s[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> (s + 1);
        int t = 0;
        for (int j = 1; j <= m; ++j)
        {
            if (s[j] == '.')
                ++h[j];
            else
                h[j] = 0;
            a[j] = max(0, h[j] - k + 1);
            while (t && a[st[t]] >= a[j])
                --t;
            int p = st[t];
            f[j] = f[p] + 1LL * (j - p) * a[j];
            ans += f[j];
            st[++t] = j;
        }
    }
    cout << ans;
}

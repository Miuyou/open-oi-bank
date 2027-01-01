#include <bits/stdc++.h>
using namespace std;
const int N = 2000010;
bool f[N];
void init(int n)
{
    f[0] = f[1] = 1;
    for (int i = 2; i * i <= n; ++i)
        if (!f[i])
            for (int j = i * i; j <= n; j += i)
                f[j] = 1;
}
int a[200010], l[200010], r[400010];
int main()
{
    int n, k, m = 1;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
        if (a[i] == 1)
            l[i] = (i > k ? l[i - k] : 0) + 1;
    }
    init(m);
    long long ans = 0;
    for (int i = n; i; --i)
    {
        if (a[i] == 1)
            r[i] = r[i + k] + 1;
        if (!f[a[i]])
        {
            long long x = i > k ? l[i - k] : 0, y = r[i + k];
            ans += (x + 1) * (y + 1) * (x + y + 2) / 2 - 1;
        }
    }
    cout << ans;
}

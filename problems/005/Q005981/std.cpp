#include <bits/stdc++.h>
using namespace std;
const int M = 1000010;
int p[M], f[M], cnt;
void init(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        if (!f[i])
            f[i] = p[++cnt] = i;
        for (int j = 1; j <= cnt && p[j] <= f[i] && p[j] <= n / i; ++j)
            f[p[j] * i] = p[j];
    }
}
int a[200010];
int main()
{
    int n, m = 1;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
    }
    init(m);
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i], k = 0;
        while (x > 1)
        {
            int t = f[x];
            ++k;
            while (x % t == 0)
                x /= t;
        }
        printf("%d%c", k ? (1 << (k - 1)) - 1 : 0, i == n ? '\n' : ' ');
    }
}

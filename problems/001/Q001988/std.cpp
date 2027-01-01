#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int p[N], lp[N], tot;
void sieve(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        if (!lp[i])
        {
            lp[i] = i;
            p[++tot] = i;
        }
        for (int j = 1; j <= tot && p[j] <= lp[i] && p[j] <= n / i; ++j)
            lp[i * p[j]] = p[j];
    }
}
int firstPos[N], lastPos[N], a[200010], diff[200010];
int main()
{
    int n, v = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        v = max(v, a[i]);
    }
    sieve(v);
    for (int i = 1; i <= n; ++i)
    {
        for (int x = a[i]; x > 1;)
        {
            int d = lp[x];
            if (!firstPos[d])
                firstPos[d] = i;
            lastPos[d] = i;
            while (x % d == 0)
                x /= d;
        }
    }
    for (int i = 1; i <= tot; ++i)
    {
        int d = p[i];
        if (!firstPos[d])
            continue;
        ++diff[firstPos[d]];
        --diff[lastPos[d]];
    }
    int num = 0, pos = 0, cnt = 0;
    for (int i = 1; i < n; ++i)
    {
        cnt += diff[i];
        if (cnt)
            continue;
        ++num;
        if (abs(2 * i - n) < abs(2 * pos - n))
            pos = i;
    }
    cout << num << ' ' << pos;
}

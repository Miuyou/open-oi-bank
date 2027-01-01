#include <bits/stdc++.h>
using namespace std;
long long x[200010], pre[200010], suf[200010];
int main()
{
    int n;
    long long l;
    cin >> n >> l;
    for (int i = 1; i <= n; ++i)
        cin >> x[i];
    x[n + 1] = l + 1;
    for (int i = 1; i <= n; ++i)
    {
        pre[i] = pre[i - 1];
        if ((n - i) % 2)
            pre[i] ^= x[i] - x[i - 1] - 1;
    }
    for (int i = n; i; --i)
    {
        suf[i] = suf[i + 1];
        if ((n - i) % 2 == 0)
            suf[i] ^= x[i] - x[i - 1] - 1;
    }
    int cnt = 0;
    long long first = 0;
    for (int i = 0; i <= n; ++i)
    {
        long long v = pre[i] ^ suf[i + 2];
        if (v >= x[i + 1] - x[i] - 1)
            continue;
        long long p = (n - i) % 2 == 0 ? x[i] + 1 + v : x[i + 1] - 1 - v;
        if (!cnt)
            first = p;
        ++cnt;
    }
    cout << cnt << " " << first;
}

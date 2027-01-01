#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int g[N], cnt[N];
int main()
{
    int n, h = 0;
    cin >> n;
    while (n--)
    {
        int x;
        cin >> x;
        h = max(h, x);
        ++cnt[x];
    }
    for (int i = 3; i <= h; i += 2)
        if (!g[i])
            for (long long p = i; p <= h; p *= i)
                for (int j = p; j <= h; j += p)
                    ++g[j];
    int s = 0;
    for (int i = 1; i <= h; ++i)
    {
        if (i % 2 == 0)
            ++g[i];
        if (cnt[i] & 1)
            s ^= g[i];
    }
    long long ans = 0;
    for (int k = 2; k <= h; ++k)
        for (int x = k; x <= h; x += k)
        {
            int t = k % 2 ? g[x / k] : 0;
            if ((g[x] ^ t) == s)
                ans += cnt[x];
        }
    cout << ans;
}

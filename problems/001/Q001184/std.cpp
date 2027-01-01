#include <bits/stdc++.h>
using namespace std;
long long give(long long &s, long long x, long long r)
{
    long long k = min(x, max(0LL, s - r));
    s -= k;
    return k;
}
int main()
{
    int n, cnt = 0;
    long long s;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
    {
        long long x, r;
        cin >> x >> r;
        if (give(s, x, r) < x)
            ++cnt;
    }
    cout << cnt << ' ' << s;
}

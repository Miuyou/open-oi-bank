#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, id = 0, cnt = 0;
    long long x, y;
    cin >> n >> x >> y;
    __int128 p = 0, q = 1;
    for (int i = 1; i <= n; ++i)
    {
        long long a, b, c;
        scanf("%lld%lld%lld", &a, &b, &c);
        long long z = a * x + b * y - c, t = a * a + b * b;
        __int128 s = (__int128)z * z;
        if (!id || s * q > p * t)
            p = s, q = t, id = i, cnt = 1;
        else if (s * q == p * t)
            ++cnt;
    }
    cout << id << " " << cnt;
}

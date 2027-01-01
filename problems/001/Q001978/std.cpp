#include <bits/stdc++.h>
using namespace std;
const int N = 3000000 + 10;
bool bad[N];
void sieve(int n)
{
    bad[0] = bad[1] = true;
    for (int i = 2; i <= n / i; ++i)
    {
        if (bad[i])
            continue;
        for (int j = i * i; j <= n; j += i)
            bad[j] = true;
    }
}
long long ways(int x)
{
    if (x < 0)
        return 0;
    return 1LL * (x + 1) * (x + 2) / 2;
}
int main()
{
    int a, b, c;
    cin >> a >> b >> c;
    int s = a + b + c;
    sieve(s);
    long long ans = 0;
    for (int p = 2; p <= s; ++p)
    {
        if (bad[p])
            continue;
        long long cnt = ways(p);
        cnt -= ways(p - a - 1) + ways(p - b - 1) + ways(p - c - 1);
        cnt += ways(p - a - b - 2) + ways(p - a - c - 2) + ways(p - b - c - 2);
        cnt -= ways(p - s - 3);
        ans += cnt;
    }
    cout << ans;
}

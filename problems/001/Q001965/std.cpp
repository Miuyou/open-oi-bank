#include <bits/stdc++.h>
using namespace std;
const int N = 2000000 + 10;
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
int a[5010];
int main()
{
    int n, v = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        v = max(v, a[i]);
    }
    sieve(2 * v);
    int one = 0, even = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] == 1)
            ++one;
        if (a[i] % 2 == 0 && !bad[a[i] + 1])
            ++even;
    }
    int size = one + (even > 0);
    if (size >= 3)
    {
        cout << size << ' ' << max(1, even);
        return 0;
    }
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j < i; ++j)
            if (!bad[a[i] + a[j]])
                ++cnt;
    if (cnt)
        cout << 2 << ' ' << cnt;
    else
        cout << 1 << ' ' << n;
}

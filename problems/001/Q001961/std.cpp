#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
bool bad[N];
int main()
{
    long long l, r;
    cin >> l >> r;
    for (long long d = 2; d * d <= r; ++d)
    {
        long long b = d * d;
        for (long long x = (l + b - 1) / b * b; x <= r; x += b)
            bad[x - l] = true;
    }
    int cnt = 0;
    long long sum = 0;
    for (long long x = l; x <= r; ++x)
    {
        if (bad[x - l])
            continue;
        ++cnt;
        sum += x;
    }
    cout << cnt << ' ' << sum;
}

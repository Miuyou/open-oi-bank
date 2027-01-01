#include <bits/stdc++.h>
using namespace std;
map<long long, long long> delta;
int main()
{
    long long n, a;
    cin >> n >> a;
    long long sum = n;
    for (long long t = 1; t < n; t *= 2)
        for (int j = 0; j < 2; ++j)
        {
            long long x = n / t + j, c = j ? n % t : t - n % t;
            if (x <= 1 || !c)
                continue;
            long long u = x / 2, v = x - u;
            sum += c * a * x;
            delta[x] += c * (x * x - a * x - u * u - v * v);
        }
    long long ans = LLONG_MAX, id = 0, cnt = 0, last = 1;
    delta[n + 1] = 0;
    for (auto [x, d] : delta)
    {
        if (sum < ans)
        {
            ans = sum;
            id = last;
            cnt = 0;
        }
        if (sum == ans)
            cnt += x - last;
        sum += d;
        last = x;
    }
    cout << ans << " " << id << " " << cnt;
}
